#include "g_local.h"
#include "g_anticheat.h"

/*
==================
Anti-Cheat Integration Module
==================
This module provides convenient integration hooks for g_anticheat
into the main game code at critical checkpoints.
It should be called from existing game functions to enable anti-cheat.
*/

// ============================================================================
// INTEGRATION POINTS FOR g_client.cpp
// ============================================================================

void AC_OnClientConnect(int clientNum, const char *userinfo) {
    // Called from ClientConnect when a player joins the server
    AC_PlayerConnect(clientNum);
}

void AC_OnClientDisconnect(int clientNum) {
    // Called from ClientDisconnect when a player leaves
    AC_PlayerDisconnect(clientNum);
}

void AC_OnClientUserinfoChanged(int clientNum) {
    // Called from ClientUserinfoChanged to validate player info
    acClientData_t *ac = AC_GetClientData(clientNum);
    
    if (!ac || !ac->active) {
        return;
    }
    
    // Additional validation could go here
    // E.g., monitor name changes, unusual info patterns
}

// ============================================================================
// INTEGRATION POINTS FOR g_combat.cpp
// ============================================================================

void AC_OnDamageDealt(int attacker, int target, int weapon, int hitRegion, const trace_t *tr, vec3_t hitPos) {
    // Called from G_Damage after damage is applied
    // This records the hit for statistical analysis
    
    if (attacker >= 0 && attacker < MAX_CLIENTS) {
        AC_RegisterHit(attacker, target, weapon, hitRegion, tr, hitPos);
    }
}

void AC_OnWeaponFired(int clientNum, int weapon) {
    // Called when a weapon fires (from weapon code)
    // This tracks shots for accuracy calculations
    AC_RegisterShot(clientNum, weapon);
}

// ============================================================================
// INTEGRATION POINTS FOR command handling
// ============================================================================

qboolean AC_OnClientCommand(int clientNum, const char *cmd) {
    // Called before/after command execution
    // Can be used to restrict commands for quarantined players
    
    acClientData_t *ac = AC_GetClientData(clientNum);
    
    if (!ac || !ac->active) {
        return qtrue;  // Allow if not active
    }
    
    // Quarantined players can't use certain commands
    if (ac->suspicion.inQuarantine) {
        if (!Q_stricmp(cmd, "deploy") || !Q_stricmp(cmd, "vehicle") ||
            !Q_stricmp(cmd, "teamvote") || !Q_stricmp(cmd, "callvote")) {
            return qfalse;  // Block command
        }
    }
    
    return qtrue;  // Allow command
}

// ============================================================================
// INTEGRATION POINTS FOR movement/physics
// ============================================================================

void AC_OnPlayerThink(int clientNum, const playerState_t *ps) {
    // Called from ClientThink to validate player movement/state
    AC_CheckPlayerMovement(clientNum, ps);
}

// ============================================================================
// ADMIN COMMANDS FOR ANTI-CHEAT MANAGEMENT
// ============================================================================

void Cmd_ACStatus_f(void) {
    // Usage: ac_status [clientnum]
    // Shows AC status for a player
    
    int clientNum;
    acClientData_t *ac;
    acSuspicion_t *susp;
    
    if (trap_Argc() < 2) {
        G_Printf("Usage: ac_status <clientnum>\n");
        AC_ListSuspiciousPlayers();
        return;
    }
    
    clientNum = atoi(trap_Argv(1));
    
    if (clientNum < 0 || clientNum >= ANTICHEAT_MAX_PLAYERS) {
        G_Printf("Invalid client number\n");
        return;
    }
    
    ac = AC_GetClientData(clientNum);
    if (!ac || !ac->active) {
        G_Printf("Client %d not active\n", clientNum);
        return;
    }
    
    susp = &ac->suspicion;
    
    G_Printf("\n=== Anti-Cheat Status ===\n");
    G_Printf("Player: %d (%s)\n", clientNum, 
        g_entities[clientNum].client ? g_entities[clientNum].client->pers.netname : "UNKNOWN");
    G_Printf("Level: %d (1=Suspicious, 2=Probably Cheating, 3=Definitely Cheating)\n", susp->level);
    G_Printf("Flags: %d\n", susp->flagCount);
    G_Printf("Reason: %s\n", susp->reason);
    G_Printf("Quarantined: %s\n", susp->inQuarantine ? "Yes" : "No");
    G_Printf("Approved: %s\n", susp->approved ? "Yes" : "No");
    G_Printf("Admin Reviewed: %s\n", susp->adminReviewed ? "Yes" : "No");
    G_Printf("\n--- Hit Statistics ---\n");
    G_Printf("Total Hits: %d\n", ac->hitHistoryIndex);
    G_Printf("Headshot Rate: %.1f%%\n", AC_GetHeadshotAccuracy(clientNum) * 100.0f);
    G_Printf("Min Reaction Time: %dms\n", ac->profile.min_reaction_time);
    G_Printf("Teleport Events: %d\n", ac->teleportCount);
}

void Cmd_ACApprove_f(void) {
    // Usage: ac_approve <clientnum>
    // Marks a player as legitimate after admin review
    
    int clientNum;
    
    if (trap_Argc() < 2) {
        G_Printf("Usage: ac_approve <clientnum>\n");
        return;
    }
    
    clientNum = atoi(trap_Argv(1));
    AC_AdminApprovePlayer(clientNum);
    
    G_Printf("Player %d approved\n", clientNum);
}

void Cmd_ACBan_f(void) {
    // Usage: ac_ban <clientnum> [reason]
    // Manually ban a player via anti-cheat system
    
    int clientNum;
    char reason[256] = "AC Manual Ban";
    
    if (trap_Argc() < 2) {
        G_Printf("Usage: ac_ban <clientnum> [reason]\n");
        return;
    }
    
    clientNum = atoi(trap_Argv(1));
    
    if (trap_Argc() > 2) {
        Q_strncpyz(reason, trap_Argv(2), sizeof(reason));
    }
    
    AC_FlagPlayer(clientNum, ANTICHEAT_DEFINITELY_CHEATING, reason);
    AC_ReportToAdmins(clientNum);
    
    // Kick player
    if (g_entities[clientNum].client) {
        trap_DropClient(clientNum, "Banned by anti-cheat system");
    }
    
    G_Printf("Player %d banned: %s\n", clientNum, reason);
}

void Cmd_ACReset_f(void) {
    // Usage: ac_reset <clientnum>
    // Clear flags for a player (admin unban)
    
    int clientNum;
    
    if (trap_Argc() < 2) {
        G_Printf("Usage: ac_reset <clientnum>\n");
        return;
    }
    
    clientNum = atoi(trap_Argv(1));
    AC_UnflagPlayer(clientNum);
    
    G_Printf("Player %d flags cleared\n", clientNum);
}

void Cmd_ACReport_f(void) {
    // Usage: ac_report <clientnum>
    // Generate and display full AC report for a player
    
    int clientNum;
    char buffer[2048];
    
    if (trap_Argc() < 2) {
        G_Printf("Usage: ac_report <clientnum>\n");
        return;
    }
    
    clientNum = atoi(trap_Argv(1));
    AC_GenerateReport(clientNum, buffer, sizeof(buffer));
    
    G_Printf("%s\n", buffer);
}

void Cmd_ACList_f(void) {
    // List all suspicious players
    AC_ListSuspiciousPlayers();
}

// ============================================================================
// COMMAND REGISTRATION
// ============================================================================

void AC_RegisterCommands(void) {
    // Register admin commands (call this from game init)
    trap_AddCommand("ac_status");
    trap_AddCommand("ac_approve");
    trap_AddCommand("ac_ban");
    trap_AddCommand("ac_reset");
    trap_AddCommand("ac_report");
    trap_AddCommand("ac_list");
}
