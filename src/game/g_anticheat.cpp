#include "g_local.h"
#include "g_anticheat.h"

// ============================================================================
// CVARS & GLOBALS
// ============================================================================

cvar_t      *g_ac_enable;              // Master on/off
cvar_t      *g_ac_autoban;             // Auto-ban on definite detection
cvar_t      *g_ac_headshot_threshold;  // Percentage (0.0 - 1.0)
cvar_t      *g_ac_accuracy_threshold;  // Percentage (0.0 - 1.0)
cvar_t      *g_ac_reaction_threshold;  // Milliseconds
cvar_t      *g_ac_verbose;             // Debug logging

static acClientData_t   g_acData[ANTICHEAT_MAX_PLAYERS];
static acAnomalyLog_t   g_acGlobalLog[256];
static int              g_acGlobalLogIndex = 0;

// ============================================================================
// INITIALIZATION & MANAGEMENT
// ============================================================================

void AC_Init(void) {
    int i;
    
    g_ac_enable = trap_Cvar_Get("g_ac_enable", "1", CVAR_SERVERINFO | CVAR_ARCHIVE);
    g_ac_autoban = trap_Cvar_Get("g_ac_autoban", "0", CVAR_ARCHIVE);
    g_ac_headshot_threshold = trap_Cvar_Get("g_ac_headshot_threshold", "0.85", CVAR_ARCHIVE);
    g_ac_accuracy_threshold = trap_Cvar_Get("g_ac_accuracy_threshold", "0.95", CVAR_ARCHIVE);
    g_ac_reaction_threshold = trap_Cvar_Get("g_ac_reaction_threshold", "50", CVAR_ARCHIVE);
    g_ac_verbose = trap_Cvar_Get("g_ac_verbose", "0", 0);
    
    // Initialize all client data
    for (i = 0; i < ANTICHEAT_MAX_PLAYERS; i++) {
        AC_ResetClient(i);
    }
    
    G_LogPrintf("Anti-Cheat System initialized\n");
}

void AC_Shutdown(void) {
    G_LogPrintf("Anti-Cheat System shutdown\n");
}

void AC_ResetClient(int clientNum) {
    int i, j;
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    memset(ac, 0, sizeof(*ac));
    
    ac->clientNum = clientNum;
    ac->active = (clientNum < level.maxclients) ? qtrue : qfalse;
    
    for (i = 0; i < NUM_WEAPONS; i++) {
        ac->weaponStats[i].weapon = i;
        ac->weaponStats[i].lastProfileUpdate = level.time;
    }
    
    VectorCopy(vec3_origin, ac->lastValidPosition);
    ac->profile.lastUpdateTime = level.time;
    ac->suspicion.clientNum = clientNum;
}

void AC_PlayerConnect(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        AC_ResetClient(clientNum);
        g_acData[clientNum].active = qtrue;
        
        if (g_ac_verbose->integer) {
            G_LogPrintf("AC: Player connected: %d\n", clientNum);
        }
    }
}

void AC_PlayerDisconnect(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        g_acData[clientNum].active = qfalse;
        
        if (g_ac_verbose->integer) {
            G_LogPrintf("AC: Player disconnected: %d\n", clientNum);
        }
    }
}

// ============================================================================
// HIT RECORDING & WEAPON TRACKING
// ============================================================================

void AC_RegisterShot(int clientNum, int weapon) {
    acClientData_t *ac;
    
    if (!g_ac_enable->integer || clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    if (!ac->active) {
        return;
    }
    
    if (weapon >= 0 && weapon < NUM_WEAPONS) {
        ac->weaponStats[weapon].shots++;
    }
}

void AC_RegisterHit(int attacker, int target, int weapon, int hitRegion, const trace_t *tr, vec3_t position) {
    acClientData_t *ac;
    acHitRecord_t *hit;
    gclient_t *ent;
    int idx;
    
    if (!g_ac_enable->integer || attacker < 0 || attacker >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[attacker];
    if (!ac->active) {
        return;
    }
    
    // Record hit in history for pattern detection
    idx = ac->hitHistoryIndex % ANTICHEAT_STAT_WINDOW;
    hit = &ac->hitHistory[idx];
    
    hit->clientNum = attacker;
    hit->timestamp = level.time;
    hit->targetNum = target;
    hit->weapon = weapon;
    hit->hitRegion = hitRegion;
    
    if (position) {
        VectorCopy(position, hit->position);
    }
    if (tr) {
        hit->trace = *tr;
        if (tr->fraction < 1.0f) {
            hit->distance = (int)(Distance(g_entities[attacker].r.currentOrigin, tr->endpos) * 100.0f);
        }
    }
    
    ent = g_entities[attacker].client;
    if (ent) {
        VectorCopy(ent->ps.viewangles, hit->angles);
        VectorCopy(ent->ps.velocity, hit->velocity);
    }
    
    ac->hitHistoryIndex++;
    
    // Update weapon stats
    if (weapon >= 0 && weapon < NUM_WEAPONS) {
        ac->weaponStats[weapon].hits++;
        ac->weaponStats[weapon].lastKillTime = level.time;
        
        if (hitRegion == HITREGION_HEAD) {
            ac->weaponStats[weapon].headshotKills++;
            ac->weaponStats[weapon].headshotPercent = 
                (float)ac->weaponStats[weapon].headshotKills / 
                (float)(ac->weaponStats[weapon].headshotKills + ac->weaponStats[weapon].bodyshots + 
                       ac->weaponStats[weapon].legshots + 1);
        } else {
            ac->weaponStats[weapon].bodyshots++;
        }
        
        ac->weaponStats[weapon].accuracy = 
            (float)ac->weaponStats[weapon].hits / 
            (float)(ac->weaponStats[weapon].shots + 1);
    }
    
    // Track reaction times
    if (ac->profile.min_reaction_time == 0 || ac->profile.min_reaction_time > ac->actionTimeDelta) {
        ac->profile.min_reaction_time = ac->actionTimeDelta;
    }
}

// ============================================================================
// STATISTICAL ANALYSIS
// ============================================================================

float AC_GetHeadshotAccuracy(int clientNum) {
    acClientData_t *ac;
    int i;
    int totalHeadshots = 0;
    int totalKills = 0;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0.0f;
    }
    
    ac = &g_acData[clientNum];
    
    for (i = 0; i < NUM_WEAPONS; i++) {
        totalHeadshots += ac->weaponStats[i].headshotKills;
        totalKills += ac->weaponStats[i].headshotKills + ac->weaponStats[i].bodyshots + ac->weaponStats[i].legshots;
    }
    
    if (totalKills == 0) {
        return 0.0f;
    }
    
    return (float)totalHeadshots / (float)totalKills;
}

float AC_GetWeaponAccuracy(int clientNum, int weapon) {
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS || weapon < 0 || weapon >= NUM_WEAPONS) {
        return 0.0f;
    }
    
    ac = &g_acData[clientNum];
    return ac->weaponStats[weapon].accuracy;
}

float AC_GetAverageReactionTime(int clientNum) {
    acClientData_t *ac;
    int i, validCount = 0;
    int totalDelta = 0;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0.0f;
    }
    
    ac = &g_acData[clientNum];
    
    // Calculate average of reaction times in hit history
    for (i = 0; i < ac->hitHistoryIndex && i < ANTICHEAT_STAT_WINDOW; i++) {
        if (ac->hitHistory[i].timestamp > 0) {
            int delta = ac->hitHistory[i].timestamp - ac->hitHistory[i > 0 ? i - 1 : 0].timestamp;
            if (delta > 0 && delta < 1000) {  // Ignore outliers
                totalDelta += delta;
                validCount++;
            }
        }
    }
    
    if (validCount == 0) {
        return 0.0f;
    }
    
    return (float)totalDelta / (float)validCount;
}

int AC_DetectSprayPattern(int clientNum, int weapon) {
    acClientData_t *ac;
    int i, windowStart;
    float variance = 0.0f;
    int samples = 0;
    acHitRecord_t *lastHit = NULL;
    vec3_t angleDiff;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS || weapon < 0 || weapon >= NUM_WEAPONS) {
        return 0;
    }
    
    ac = &g_acData[clientNum];
    
    // Analyze angle changes between consecutive shots
    windowStart = ac->hitHistoryIndex - ANTICHEAT_STAT_WINDOW;
    if (windowStart < 0) {
        windowStart = 0;
    }
    
    for (i = windowStart; i < ac->hitHistoryIndex; i++) {
        int idx = i % ANTICHEAT_STAT_WINDOW;
        acHitRecord_t *hit = &ac->hitHistory[idx];
        
        if (hit->weapon == weapon && hit->timestamp > 0) {
            if (lastHit && lastHit->timestamp > 0) {
                // Calculate angle smoothness
                VectorSubtract(hit->angles, lastHit->angles, angleDiff);
                float angleMag = VectorLength(angleDiff);
                
                // Perfect spray shows extremely consistent angle adjustments
                // (Too perfect = suspicious)
                if (angleMag > 0.1f) {
                    variance += angleMag;
                    samples++;
                }
            }
            lastHit = hit;
        }
    }
    
    if (samples < 5) {
        return 0;  // Not enough samples
    }
    
    float avgVariance = variance / (float)samples;
    
    // If variance is too low (pattern too perfect), flag as suspicious
    if (avgVariance < 0.15f) {
        return 1;  // Spray pattern detected
    }
    
    return 0;
}

int AC_DetectAimSnap(int clientNum) {
    acClientData_t *ac;
    int i, snapCount = 0;
    float maxAngleDelta = 0.0f;
    acHitRecord_t *lastHit = NULL;
    vec3_t angleDiff;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0;
    }
    
    ac = &g_acData[clientNum];
    
    // Look for sudden, large angle changes (aim snapping)
    for (i = 0; i < ac->hitHistoryIndex && i < ANTICHEAT_STAT_WINDOW; i++) {
        int idx = i % ANTICHEAT_STAT_WINDOW;
        acHitRecord_t *hit = &ac->hitHistory[idx];
        
        if (hit->timestamp > 0 && lastHit && lastHit->timestamp > 0) {
            int timeDelta = hit->timestamp - lastHit->timestamp;
            
            if (timeDelta > 0 && timeDelta < 200) {  // Within 200ms (human reaction time)
                VectorSubtract(hit->angles, lastHit->angles, angleDiff);
                float angleDelta = VectorLength(angleDiff);
                
                // Large snap followed by immediate accurate hit = suspicious
                if (angleDelta > 45.0f) {  // 45 degree snap
                    snapCount++;
                }
                
                maxAngleDelta = fmaxf(maxAngleDelta, angleDelta);
            }
        }
        
        lastHit = hit;
    }
    
    // Flag if multiple large snaps detected
    if (snapCount >= 3) {
        return snapCount;
    }
    
    return 0;
}

// ============================================================================
// MOVEMENT VALIDATION
// ============================================================================

void AC_CheckPlayerMovement(int clientNum, const playerState_t *ps) {
    acClientData_t *ac;
    float distMoved;
    float maxSpeed;
    gclient_t *client;
    
    if (!g_ac_enable->integer || clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS || !ps) {
        return;
    }
    
    ac = &g_acData[clientNum];
    if (!ac->active) {
        return;
    }
    
    // Check for teleportation (position change > expected max speed)
    if (level.time - ac->lastPositionCheck > 50) {  // Check every 50ms
        client = g_entities[clientNum].client;
        
        if (client && !VectorCompare(ac->lastValidPosition, vec3_origin)) {
            distMoved = Distance(ac->lastValidPosition, ps->origin);
            
            // Max speed in ET is approximately 320 units per second
            // Over 50ms: ~16 units is normal
            // Over 50ms: >30 units is suspicious
            maxSpeed = 30.0f;  // Conservative limit
            
            if (distMoved > maxSpeed) {
                ac->teleportCount++;
                
                if (ac->teleportCount > 5 && level.time - ac->lastPositionCheck < 500) {
                    AC_FlagPlayer(clientNum, ANTICHEAT_PROBABLY_CHEATING, "Teleport/warp detected");
                }
            } else {
                ac->teleportCount = 0;  // Reset if legitimate movement
            }
        }
        
        VectorCopy(ps->origin, ac->lastValidPosition);
        ac->lastPositionCheck = level.time;
    }
}

// ============================================================================
// ANOMALY DETECTION
// ============================================================================

int AC_AnalyzeStatistics(int clientNum) {
    acClientData_t *ac;
    acSuspicion_t *susp;
    int anomalyCount = 0;
    float headshot_percent;
    float avg_accuracy;
    int min_reaction_time;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0;
    }
    
    ac = &g_acData[clientNum];
    susp = &ac->suspicion;
    
    // Need minimum sample size
    if (ac->hitHistoryIndex < ANTICHEAT_MIN_SAMPLES) {
        return 0;
    }
    
    headshot_percent = AC_GetHeadshotAccuracy(clientNum);
    avg_accuracy = AC_GetWeaponAccuracy(clientNum, WP_GARAND);  // Check primary weapon
    min_reaction_time = ac->profile.min_reaction_time;
    
    // Check 1: Impossible headshot rate
    if (headshot_percent > g_ac_headshot_threshold->value) {
        anomalyCount++;
        AC_FlagPlayer(clientNum, ANTICHEAT_SUSPICIOUS, 
            va("Headshot rate: %.1f%%", headshot_percent * 100.0f));
    }
    
    // Check 2: Impossible accuracy
    if (avg_accuracy > g_ac_accuracy_threshold->value && ac->weaponStats[WP_GARAND].shots > 20) {
        anomalyCount++;
        AC_FlagPlayer(clientNum, ANTICHEAT_SUSPICIOUS, 
            va("Accuracy: %.1f%%", avg_accuracy * 100.0f));
    }
    
    // Check 3: Impossible reaction time
    if (min_reaction_time > 0 && min_reaction_time < g_ac_reaction_threshold->value) {
        anomalyCount++;
        AC_FlagPlayer(clientNum, ANTICHEAT_PROBABLY_CHEATING, 
            va("Reaction time: %dms (impossibly fast)", min_reaction_time));
    }
    
    return anomalyCount;
}

int AC_AnalyzeKillClumps(int clientNum) {
    acClientData_t *ac;
    int i, clumpCount = 0;
    acHitRecord_t *lastHit = NULL;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0;
    }
    
    ac = &g_acData[clientNum];
    
    // Detect multiple kills in impossibly short time
    for (i = 0; i < ac->hitHistoryIndex && i < ANTICHEAT_STAT_WINDOW; i++) {
        int idx = i % ANTICHEAT_STAT_WINDOW;
        acHitRecord_t *hit = &ac->hitHistory[idx];
        
        if (hit->timestamp > 0 && lastHit && lastHit->timestamp > 0) {
            int timeDelta = hit->timestamp - lastHit->timestamp;
            
            // More than 5 kills in 1 second = suspicious
            if (timeDelta < 200) {
                clumpCount++;
                if (clumpCount > ANTICHEAT_DAMAGE_CLUMP_THRESHOLD) {
                    AC_FlagPlayer(clientNum, ANTICHEAT_SUSPICIOUS, "Kill clumping detected");
                    return 1;
                }
            } else {
                clumpCount = 0;  // Reset
            }
        }
        
        lastHit = hit;
    }
    
    return 0;
}

int AC_AnalyzeMovement(int clientNum) {
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return 0;
    }
    
    ac = &g_acData[clientNum];
    
    if (ac->teleportCount > 10) {
        return 1;
    }
    
    return 0;
}

int AC_AnalyzeDamageTraces(int clientNum) {
    // This would validate damage traces against replayed server state
    // Checks for ghost/wallhack damage
    // Complex implementation would require damage trace storage
    
    return 0;
}

// ============================================================================
// QUARANTINE & ENFORCEMENT
// ============================================================================

void AC_FlagPlayer(int clientNum, int level, const char *reason) {
    acClientData_t *ac;
    acSuspicion_t *susp;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    susp = &ac->suspicion;
    
    if (level > susp->level) {
        susp->level = level;
    }
    
    susp->lastFlagTime = level.time;
    susp->flagCount++;
    
    if (susp->firstFlagTime == 0) {
        susp->firstFlagTime = level.time;
    }
    
    Q_strncpyz(susp->reason, reason, sizeof(susp->reason));
    
    if (g_ac_verbose->integer) {
        G_LogPrintf("AC: Flagged player %d (level %d): %s\n", clientNum, level, reason);
    }
    
    // Auto-quarantine on PROBABLY_CHEATING and above
    if (level >= ANTICHEAT_PROBABLY_CHEATING && !susp->inQuarantine) {
        AC_QuarantinePlayer(clientNum);
    }
    
    // Auto-ban on DEFINITELY_CHEATING
    if (level >= ANTICHEAT_DEFINITELY_CHEATING && g_ac_autoban->integer && !susp->reported) {
        AC_ReportToAdmins(clientNum);
    }
}

void AC_UnflagPlayer(int clientNum) {
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    ac->suspicion.level = 0;
    ac->suspicion.flagCount = 0;
    
    if (ac->suspicion.inQuarantine) {
        AC_ReleaseFromQuarantine(clientNum);
    }
}

void AC_QuarantinePlayer(int clientNum) {
    acClientData_t *ac;
    gclient_t *client;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    ac->suspicion.inQuarantine = qtrue;
    
    client = g_entities[clientNum].client;
    if (client) {
        // Restrict certain features: vehicle access, explosives, etc.
        // This is game-specific - adjust as needed
        trap_SendServerCommand(clientNum, "chat \"^1Anti-Cheat Notice: Suspicious activity detected. Under review.\"");
    }
    
    G_LogPrintf("AC: Player %d quarantined\n", clientNum);
}

void AC_ReleaseFromQuarantine(int clientNum) {
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    ac->suspicion.inQuarantine = qfalse;
    
    G_LogPrintf("AC: Player %d released from quarantine\n", clientNum);
}

void AC_AdminApprovePlayer(int clientNum) {
    acClientData_t *ac;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    ac->suspicion.approved = qtrue;
    ac->suspicion.adminReviewed = qtrue;
    AC_ReleaseFromQuarantine(clientNum);
    
    G_LogPrintf("AC: Player %d approved by admin\n", clientNum);
}

// ============================================================================
// REPORTING & LOGGING
// ============================================================================

void AC_ReportToAdmins(int clientNum) {
    acClientData_t *ac;
    char buffer[1024];
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    ac->suspicion.reported = qtrue;
    
    AC_GenerateReport(clientNum, buffer, sizeof(buffer));
    
    // Log to file
    trap_FS_FOpenFile(va("anticheat/report_%d_%d.txt", clientNum, level.time), 
                      NULL, FS_APPEND);
    
    G_LogPrintf("AC: Report for player %d (level %d): %s\n", clientNum, ac->suspicion.level, ac->suspicion.reason);
}

void AC_GenerateReport(int clientNum, char *buffer, int bufsize) {
    acClientData_t *ac;
    acSuspicion_t *susp;
    int i;
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        return;
    }
    
    ac = &g_acData[clientNum];
    susp = &ac->suspicion;
    
    Q_snprintf(buffer, bufsize,
        "=== Anti-Cheat Report ===\n"
        "Client: %d (%s)\n"
        "Level: %d (1=Suspicious, 2=Probably Cheating, 3=Definitely Cheating)\n"
        "Flags: %d\n"
        "Reason: %s\n"
        "First Flagged: %d\n"
        "Last Flagged: %d\n"
        "\n--- Statistics ---\n"
        "Total Hits: %d\n"
        "Headshot Rate: %.1f%%\n"
        "Min Reaction Time: %dms\n"
        "Spray Pattern Anomalies: %d\n"
        "Aim Snap Detections: %d\n"
        "Teleport Events: %d\n",
        
        clientNum,
        g_entities[clientNum].client ? g_entities[clientNum].client->pers.netname : "UNKNOWN",
        susp->level,
        susp->flagCount,
        susp->reason,
        susp->firstFlagTime,
        susp->lastFlagTime,
        ac->hitHistoryIndex,
        AC_GetHeadshotAccuracy(clientNum) * 100.0f,
        ac->profile.min_reaction_time,
        AC_DetectSprayPattern(clientNum, WP_GARAND),
        AC_DetectAimSnap(clientNum),
        ac->teleportCount
    );
}

void AC_ListSuspiciousPlayers(void) {
    int i;
    acClientData_t *ac;
    acSuspicion_t *susp;
    
    G_LogPrintf("\n=== Suspicious Players ===\n");
    
    for (i = 0; i < ANTICHEAT_MAX_PLAYERS; i++) {
        ac = &g_acData[i];
        susp = &ac->suspicion;
        
        if (ac->active && susp->level > 0) {
            G_LogPrintf("Player %d: Level %d, Flags: %d, Reason: %s\n",
                i, susp->level, susp->flagCount, susp->reason);
        }
    }
}

// ============================================================================
// MAIN FRAME FUNCTION - CALLED EACH GAME FRAME
// ============================================================================

void AC_Frame(void) {
    int i;
    acClientData_t *ac;
    static int lastCheckTime = 0;
    
    if (!g_ac_enable->integer) {
        return;
    }
    
    if (level.time - lastCheckTime < ANTICHEAT_ANOMALY_CHECK_INTERVAL) {
        return;  // Rate-limit to avoid performance impact
    }
    
    lastCheckTime = level.time;
    
    // Analyze each active player
    for (i = 0; i < level.maxclients; i++) {
        ac = &g_acData[i];
        
        if (!ac->active || g_entities[i].client == NULL) {
            continue;
        }
        
        // Skip if already approved or being reviewed
        if (ac->suspicion.approved || ac->suspicion.adminReviewed) {
            continue;
        }
        
        // Run all anomaly checks
        if (AC_AnalyzeStatistics(i) > 0) {
            // Already flagged in the check function
        }
        
        AC_AnalyzeKillClumps(i);
        AC_CheckPlayerMovement(i, &g_entities[i].client->ps);
        
        // Escalate if too many flags
        if (ac->suspicion.flagCount > 3 && ac->suspicion.level < ANTICHEAT_DEFINITELY_CHEATING) {
            AC_FlagPlayer(i, ANTICHEAT_DEFINITELY_CHEATING, "Multiple anomalies detected");
        }
    }
}

// ============================================================================
// UTILITY ACCESSORS
// ============================================================================

acClientData_t* AC_GetClientData(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        return &g_acData[clientNum];
    }
    return NULL;
}

int AC_GetSuspicionLevel(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        return g_acData[clientNum].suspicion.level;
    }
    return 0;
}

qboolean AC_IsQuarantined(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        return g_acData[clientNum].suspicion.inQuarantine;
    }
    return qfalse;
}

qboolean AC_IsApproved(int clientNum) {
    if (clientNum >= 0 && clientNum < ANTICHEAT_MAX_PLAYERS) {
        return g_acData[clientNum].suspicion.approved;
    }
    return qfalse;
}
