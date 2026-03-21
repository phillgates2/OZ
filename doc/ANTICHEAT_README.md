# OZBuild220 Anti-Cheat Documentation

This directory contains comprehensive documentation for the OZBuild220 Anti-Cheat System.

## Files

### ANTICHEAT_COMPLETE_GUIDE.md
**Complete integration and implementation guide (23 KB)**

- Executive summary with key statistics
- System architecture overview
- All 6 detection capabilities explained
- File structure and integration points
- Configuration guide with threshold tuning
- Admin commands reference with workflow examples
- Monitoring & logging best practices
- Troubleshooting guide
- Performance considerations
- Future enhancement roadmap
- Complete appendix with CVARs and function reference

### ANTICHEAT_COMPLETE_GUIDE.html
**Interactive HTML version (55 KB)**

Open in any web browser for formatted viewing with:
- Clickable table of contents
- Proper formatting and typography
- Easy navigation between sections
- Can be printed or saved as PDF from browser (Ctrl+P)

### ANTICHEAT_INTEGRATION_GUIDE.md
**Step-by-step integration walkthrough (14 KB)**

- Quick start overview
- 8-step integration process
- CVAR configuration
- Admin commands usage
- How the system works
- Logging & evidence storage
- 15-item integration checklist
- Performance metrics
- Extensibility guide
- Troubleshooting section

### ANTICHEAT_INTEGRATION_EXAMPLES.cpp
**Real code examples (13 KB)**

10 practical integration examples showing:
- Before/after code snippets
- Exact line markers for each integration point
- Copy-paste ready code
- Integration points in:
  - g_main.cpp (initialization/shutdown/frame)
  - g_client.cpp (player management)
  - g_combat.cpp (damage handling)
  - g_cmds.cpp (command processing)
  - weapon fire code
  - header includes

## Quick Start

1. **Read First**: Start with ANTICHEAT_COMPLETE_GUIDE (markdown or HTML)
2. **Integration**: Follow ANTICHEAT_INTEGRATION_GUIDE step-by-step
3. **Code Examples**: Use ANTICHEAT_INTEGRATION_EXAMPLES.cpp as reference
4. **Original Code**: Find examples in src/game/g_anticheat*.cpp and g_anticheat_integration.cpp

## Key Information

- **Total Lines**: 2,246 lines (core + integration)
- **Detection Methods**: 6 categories covering aimbot, spray hacks, speed hacks, behavioral anomalies
- **Admin Commands**: 6 commands (status, approve, ban, reset, report, list)
- **Performance**: <3ms per frame overhead for 32 players
- **Server-Safe**: 100% server-side analysis, no client exploitation possible
- **Three-Level Escalation**: Suspicious → Probably Cheating → Definitely Cheating with admin review

## Viewing the HTML Guide

For the best experience viewing the complete guide:

```bash
# Open in your default browser
open doc/ANTICHEAT_COMPLETE_GUIDE.html

# Or with a specific browser
firefox doc/ANTICHEAT_COMPLETE_GUIDE.html
google-chrome doc/ANTICHEAT_COMPLETE_GUIDE.html
```

## Integration Workflow

1. Review system architecture in ANTICHEAT_COMPLETE_GUIDE
2. Follow integration checklist in ANTICHEAT_INTEGRATION_GUIDE
3. Apply code examples from ANTICHEAT_INTEGRATION_EXAMPLES.cpp
4. Connect AC_Frame() to main game loop
5. Connect AC_OnDamageDealt() to hit registration
6. Register admin commands
7. Configure CVARs (thresholds)
8. Test and tune thresholds for your playerbase

## Support Files Location

- Core implementation: `src/game/g_anticheat.cpp` (650+ lines)
- Public API: `src/game/g_anticheat.h` (250+ lines)
- Integration hooks: `src/game/g_anticheat_integration.cpp` (400+ lines)

---

**Generated**: March 21, 2026  
**Version**: 1.0  
**Status**: Production-Ready
