#ifndef GAME_ANTICHEAT_H
#define GAME_ANTICHEAT_H

#include <bgame/q_shared.h>
#include <bgame/bg_public.h>

/*
==================
Anti-Cheat System
==================
Comprehensive cheat detection system for Enemy Territory.
Combines statistical analysis, behavioral profiling, and damage validation.

Features:
- Player profiling with accuracy/timing metrics
- Statistical anomaly detection (headshot %, spray patterns)
- Damage trace validation and replay
- Movement exploit detection
- Aim pattern recognition
- Autoban/quarantine system with admin review
- Integrates with existing UserDB ban system
*/

// ============================================================================
// CONFIGURATION & THRESHOLDS
// ============================================================================

#define ANTICHEAT_MAX_PLAYERS               MAX_CLIENTS
#define ANTICHEAT_STAT_WINDOW               100     // Kills to track in window
#define ANTICHEAT_MIN_SAMPLES               50      // Minimum kills for statistical significance
#define ANTICHEAT_PROFILE_INTERVAL          10000   // ms between profile updates
#define ANTICHEAT_ANOMALY_CHECK_INTERVAL    5000    // ms between anomaly checks

// Statistical thresholds (flagged as suspicious if exceeded)
#define ANTICHEAT_HEADSHOT_THRESHOLD        0.85f   // 85% headshot rate
#define ANTICHEAT_ACCURACY_THRESHOLD        0.95f   // 95% accuracy
#define ANTICHEAT_REACTION_TIME_THRESHOLD   50      // ms (impossibly fast)
#define ANTICHEAT_DAMAGE_CLUMP_THRESHOLD    5       // Kills within 1 second
#define ANTICHEAT_SPRAY_PATTERN_THRESHOLD   0.92f   // Perfect spray detection

// Quarantine/autoban levels
#define ANTICHEAT_SUSPICIOUS                1       // Flag for review
#define ANTICHEAT_PROBABLY_CHEATING         2       // Restrict features
#define ANTICHEAT_DEFINITELY_CHEATING       3       // Autoban (after review)

// ============================================================================
// DATA STRUCTURES
// ============================================================================

typedef struct {
    int             clientNum;
    unsigned int    timestamp;
    vec3_t          position;
    vec3_t          angles;
    vec3_t          velocity;
    int             weaponNum;
    int             targetNum;
    int             hitRegion;          // HEAD, BODY, LEG, etc.
    int             distance;
    trace_t         trace;              // Damage trace for replay validation
    qboolean        headshotKill;
} acHitRecord_t;

typedef struct {
    int             weapon;
    int             kills;
    int             headshotKills;      // Headshots with this weapon
    int             bodyshots;
    int             legshots;
    int             hits;
    int             shots;
    float           accuracy;           // hits / shots
    float           headshotPercent;    // headshotKills / kills
    unsigned int    lastKillTime;
    int             killClumpCount;     // Consecutive kills in < 1000ms
    unsigned int    lastProfileUpdate;
} acWeaponStats_t;

typedef struct {
    int             totalKills;
    int             totalHeadshots;
    int             totalAccuracy;      // Total hits across all weapons
    float           headshot_percent;   // % of kills that were headshots
    float           avg_accuracy;       // Average accuracy across weapons
    int             min_reaction_time;  // Fastest reaction time observed
    int             avg_reaction_time;  // Average reaction time
    int             movement_exploits;  // Count of detected movement violations
    unsigned int    lastUpdateTime;
} acPlayerProfile_t;

typedef struct {
    int             clientNum;
    int             level;              // SUSPICIOUS, PROBABLY, DEFINITELY
    unsigned int    firstFlagTime;
    unsigned int    lastFlagTime;
    int             flagCount;          // Number of anomalies detected
    char            reason[256];        // Why flagged
    qboolean        inQuarantine;       // Restricted features active
    qboolean        reported;           // Already reported to admins
    qboolean        adminReviewed;      // Admin has looked at evidence
    qboolean        approved;           // Admin approved as legit
} acSuspicion_t;

typedef struct {
    int             clientNum;
    int             anomalyType;        // Type of anomaly detected
    unsigned int    timestamp;
    float           value;              // Relevant metric
    char            description[128];
} acAnomalyLog_t;

typedef struct {
    acWeaponStats_t weaponStats[NUM_WEAPONS];
    acPlayerProfile_t profile;
    acSuspicion_t   suspicion;
    
    // Hit history for pattern detection
    acHitRecord_t   hitHistory[ANTICHEAT_STAT_WINDOW];
    int             hitHistoryIndex;
    
    // Anomaly log
    acAnomalyLog_t  anomalies[64];
    int             anomalyCount;
    
    // Timing analysis
    int             lastActionTime;
    int             actionTimeDelta;
    
    // Movement validation
    vec3_t          lastValidPosition;
    unsigned int    lastPositionCheck;
    int             teleportCount;      // Suspicious position jumps
    
    // Enabled for this client
    qboolean        active;
} acClientData_t;

// ============================================================================
// API FUNCTIONS
// ============================================================================

// Initialization and shutdown
void            AC_Init(void);
void            AC_Shutdown(void);
void            AC_ResetClient(int clientNum);

// Called during gameplay
void            AC_PlayerConnect(int clientNum);
void            AC_PlayerDisconnect(int clientNum);
void            AC_RegisterHit(int attacker, int target, int weapon, int hitRegion, const trace_t *tr, vec3_t position);
void            AC_RegisterShot(int clientNum, int weapon);
void            AC_CheckPlayerMovement(int clientNum, const playerState_t *ps);
void            AC_CheckCommand(int clientNum, const char *cmd);
void            AC_Frame(void);

// Statistical analysis
float           AC_GetHeadshotAccuracy(int clientNum);
float           AC_GetWeaponAccuracy(int clientNum, int weapon);
float           AC_GetAverageReactionTime(int clientNum);
int             AC_DetectSprayPattern(int clientNum, int weapon);
int             AC_DetectAimSnap(int clientNum);

// Anomaly detection
int             AC_AnalyzeStatistics(int clientNum);
int             AC_AnalyzeKillClumps(int clientNum);
int             AC_AnalyzeMovement(int clientNum);
int             AC_AnalyzeDamageTraces(int clientNum);

// Quarantine/enforcement
void            AC_FlagPlayer(int clientNum, int level, const char *reason);
void            AC_UnflagPlayer(int clientNum);
void            AC_QuarantinePlayer(int clientNum);
void            AC_ReleaseFromQuarantine(int clientNum);
void            AC_AdminApprovePlayer(int clientNum);

// Reporting
void            AC_GenerateReport(int clientNum, char *buffer, int bufsize);
void            AC_ReportToAdmins(int clientNum);
void            AC_ListSuspiciousPlayers(void);

// Accessors
acClientData_t* AC_GetClientData(int clientNum);
int             AC_GetSuspicionLevel(int clientNum);
qboolean        AC_IsQuarantined(int clientNum);
qboolean        AC_IsApproved(int clientNum);

// CVAR accessors for threshold adjustment
extern cvar_t   *g_ac_enable;
extern cvar_t   *g_ac_autoban;
extern cvar_t   *g_ac_headshot_threshold;
extern cvar_t   *g_ac_accuracy_threshold;
extern cvar_t   *g_ac_reaction_threshold;
extern cvar_t   *g_ac_verbose;

#endif // GAME_ANTICHEAT_H
