# Editable CVARs and Commands Guide

This guide includes only editable server-side cvars from src/game and all documented admin/server commands.

Total editable cvars documented: 90

Total documented commands: 7

## Commands and How To Use Them

### cvarget

Purpose: get a player's CVAR value

Usage: !cvarget player cvar

How to use: Description !cvarget requests the value of a CVAR from a target player.

### cvarset

Purpose: set a player's CVAR value

Usage: !cvarset player cvar value

How to use: Description !cvarset sends a CVAR/value pair to a target player's client.

### firegod

Purpose: set player on fire with god mode

Usage: !firegod player on|off

How to use: Description !firegod toggles fire-god mode for a target player. Use the optional argument to force a specific state.

### give

Purpose: gives a player something

Usage: !give player item arg

How to use: Description !give gives a target player an item or resource. Typical items include health , ammo , weapons , xp , and skill .

### lol

Purpose: rain grenades on players

Usage: !lol player num

How to use: Description lol rains grenades on players. This causes a single grenade to drop on every player at once.

### pconexec

Purpose: execute command in player console

Usage: !pconexec player command argument

How to use: Description !pconexec executes a command on the target player's client console.

### status

Purpose: display server resources

Usage: !status all

How to use: Description status displays critical server resources which may help determine when a server is reaching its limits due to gameplay, maps, settings and other complexities. Some of the resources listed track game-engine limits which if hit will result in a server crash. If all is specified, the output is shown on all players' consoles. Watermarks (high indicators) only apply to the current match. Heap amounts simply track memory used for a particular feature. Rates are averaged over the last 15 seconds.

## Editable CVARs

How to set a cvar: use set or seta with the cvar name and value in your server config or console.

### dedicated

Purpose: set server mode

Default: 0

How to use: Description dedicated sets the server mode.

### g_alliedmaxlives

Purpose: sets maximum number of lives for Allied players

Default: 0

How to use: Description g_alliedmaxlives sets maximum number of lives for Allied players. Setting num to 0 disables max lives enforcement and allows unlimited lives. This cvar is superceded by .

### g_ammoRechargeTime

Purpose: set time interval between ammo-pack cabinet respawns

Default: 60000

How to use: Description g_ammoRechargeTime sets the time interval in milliseconds between ammo-pack cabinet respawns.

### g_axismaxlives

Purpose: sets maximum number of lives for Axis players

Default: 0

How to use: Description g_axismaxlives sets maximum number of lives for Axis players. Setting num to 0 disables max lives enforcement and allows unlimited lives. This cvar is superceded by .

### g_bannerLocation

Purpose: set banner location

Default: 0

How to use: Description g_bannerLocation sets the location used to display banners on client screens.

### g_banners

Purpose: set number of banners to display

Default: 0

How to use: Description g_banners sets the number of banners to display. A value of 0 disables displaying of any banners. A positive value will require corresponding g_banner{1.. num } variables to be defined. For example, if num is 3 then the following is applicable: set g_banner1 "Message text 1." set g_banner2 "Message text 2." set g_banner3 "Message text 3."

### g_bannerTime

Purpose: set the duration of display for each banner

Default: 5

How to use: Description g_bannerTime sets the duration of display for each banner in seconds. The minimum value for this cvar is 5 seconds. If set less than that, it will default to this time.

### g_bluelimbotime

Purpose: the amount of time between Allied team respawns

Default: 30000

How to use: Description g_bluelimbotime specifies the time interval in milliseconds between Allied respawns. This cvar is used for the actual calculations in-game and is latched, meaning it cannot be changed during a match. Mapscripts set this cvar, and the cvar overrides this as well. Consequently, should be used to set custom spawn times, and this cvar should not be used at all.

### g_censorPenalty

Purpose: set bitflags for censorship penalties

Default: 0

How to use: Description g_censorPenalty sets bitflags for censorship penalties. Flags 1 and 4 are mutually exclusive.

### g_complaintlimit

Purpose: sets the maximum number of complaints a player can receive per map

Default: 6

How to use: Description g_complaintlimit sets the maximum number of complaints a player can receive per map. The counter for each player is reset when a map begins. Setting num to 0 disables complaints kicking.

### g_debugMove

Purpose: enables debug information for player movement

Default: 0

How to use: Description g_debugMove enables debug information for player movement. This cvar should only be used by developers. Setting num to 0 disables debug (default), 1 enables most debug output, and 2 or higher enables debug for sliding and moving.

### g_debugSkills

Purpose: enables debugging of the skills system

Default: 0

How to use: Description g_debugSkills enables debugging of the skills system. This cvar should only be used by developers. Setting num to 0 disables debugging, 1 enables debug output to console, and 2 also logs debug to disk.

### g_defaultSkills

Purpose: default skill loadout for connecting players

Default: ""

How to use: Description g_defaultSkills defines the default skill levels for each skill class a player will start at on connection to the server. Players that are already on the server will get these defaults applied on map changes if their current level for each individual class is less than the default specified. If the number of arguments does not total 7, or the cvar is empty, the cvar will default to 0 for all skill classes. You may specify 0 to 5 for each skill class.

### g_disableComplaints

Purpose: disables fiendly death complaints for certain weapons

Default: 0

How to use: Description g_disableComplaints disables fiendly death complaints for certain weapons.

### g_dropAmmo

Purpose: enables ammo crate drops on field ops death

Default: 0

How to use: Description g_dropAmmo enables ammo crate drops on field ops death. Setting num to 0 disables the feature, while anything greater than 0 is the number of ammo crates to drop when a field ops dies. Ammo crate drops are expensive. Each crate consumes a game-engine entity which is limited and adds to network traffic load. If you are not careful, high numbers of field ops in conjunction with this cvar set to a high number may lead to entity exhaustion. Use to monitor game entities.

### g_dropHealth

Purpose: enables heath pack drops on medic death

Default: 0

How to use: Description g_dropHealth enables health pack drops on medic death. Setting num to 0 disables the feature, while anything greater than 0 is the number of heath packs to drop when a medic dies. Health pack drops are expensive. Each pack consumes a game-engine entity which is limited and adds to network traffic load. If you are not careful, high numbers of medics in conjunction with this cvar set to a high number may lead to entity exhaustion. Use to monitor game entities.

### g_fear

Purpose: awards a kill to on attacker if their victim suicides

Default: 0

How to use: Description g_fear awards a kill to on attacker if their victim suicides during the specified time period. Time is in milliseconds, and anything above 0 enables this feature. If the time between the time an attacker hits a victim and the time the victim suicides is less than the time specified by g_fear , a kill is awarded to that attacker.

### g_filterBan

Purpose: filters players joining the server

Default: 1

How to use: Description g_filterBan filters players joining the server.

### g_forcerespawn

Purpose: forces a player to go into limbo after a specified amount of time

Default: 0

How to use: Description g_forcerespawn forces a player to go into limbo after a specified amount of time. time is in seconds. time of 0 disables the feature, while anything above forces a player into limbo to respawn after the specified amount of time has passed.

### g_friendlyFire

Purpose: enables friendly fire damage

Default: 1

How to use: Description g_friendlyFire enables friendly fire damage. Reflectable friendly fire damage returns a specified percentage of friendly fire damage to the attacker.

### g_gametype

Purpose: set general mode of gameplay

Default: 4

How to use: Description g_gametype sets the general mode of gameplay.

### g_goomba

Purpose: enables damage from above

Default: 0

How to use: Description g_goomba enables damage from above (think Super Mario Bros). If a falling player lands on another player, the victim will receive damage and break the fall of the falling player. factor is the multiplier of damage the victim will receive from the falling player's falling damage. For example, if a falling player would have received 20 damage on landing on the ground, and factor is 4, the victim will receive 100 points damage. factor of 0 disables this feature.

### g_gravity

Purpose: sets the amount of gravity

Default: 800

How to use: Description g_gravity sets the amount of gravity in the world. This cvar is automatically set by the game at the beginning of the match to 800 .

### g_headshot

Purpose: set bitflags for headshot beahvior

Default: 0

How to use: Description g_headshot sets bitflags for headshot behavior. A value of 0 disables this functionality.

### g_healthRechargeTime

Purpose: set time interval between ammo-pack cabinet respawns

Default: 10000

How to use: Description g_healthRechargeTime sets the time interval in milliseconds between health-pack cabinet respawns.

### g_heavyWeaponRestriction

Purpose: sets a limit of heavy weapons that can be used at once per team

Default: 100

How to use: Description g_heavyWeaponRestriction sets a limit of heavy weapons that can be used at once per team based on the number of players on the team. For each type of heavy weapon, a team can have only the specified percentage of the team's total players using that weapon.

### g_inactivity

Purpose: set player inactivity limit

Default: 0

How to use: Description g_inactivity sets the limit in seconds of player inactivity permitted before player is automatically kicked. A value of 0 disables this feature.

### g_intermissionReadyPercent

Purpose: sets the percentage of 'readied' players needed to end intermission

Default: 100

How to use: Description g_intermissionReadyPercent sets the percentage of 'readied' players needed to end intermission. If this percentage isn't reached, intermission will end when the timer expires.

### g_intermissionTime

Purpose: sets the intermission duration

Default: 60

How to use: Description g_intermissionTime sets the duration in seconds for end-of-match intermission. Intermission may end sooner if the required percentage of players indicate that they are ready.

### g_ipcomplaintlimit

Purpose: set maximum number of unique complaints allowed for a player

Default: 3

How to use: Description g_ipcomplaintlimit sets the maximum number of unique (by IP address) complaints a player may have filed against them before they are automatically kicked.

### g_killingSpree

Purpose: set killing spree mode

Default: 0

How to use: Description g_killingSpree sets the killing spree mode.

### g_killSpreeLevels

Purpose: set killing spree XP milestones

Default: "5 10 15 20 25 30"

How to use: Description g_killSpreeLevels sets the XP milestones at which killing spree levels are triggered. The number of levels if fixed at 6 and all levels must be specified or the setting will be ignored.

### g_knockback

Purpose: set knockback effect

Default: 1000

How to use: Description g_knockback sets the primary scalar value used to calculate how far a player is knocked back when receiving damage.

### g_levels_battlesense

Purpose: graduated levels of battlesense XP

Default: ""

How to use: Description g_levels_battlesense defines the graduated levels of battlesense XP. Between 1-5 integers are used to specify the amount of XP required for each level. Omitting values will disable any of the levels higher than those specified. A value of -1 for any skill level also disables that particular level, although the associated skills will still be gained when reaching a higher level, if allowed. Leaving the value blank causes the default values to be used: "20 50 90 140 200" .

### g_levels_lightweapons

Purpose: graduated levels of lightweapons XP

Default: ""

How to use: Description g_levels_lightweapons defines the graduated levels of lightweapons XP. Between 1-5 integers are used to specify the amount of XP required for each level. Omitting values will disable any of the levels higher than those specified. A value of -1 for any skill level also disables that particular level, although the associated skills will still be gained when reaching a higher level, if allowed. Leaving the value blank causes the default values to be used: "20 50 90 140 200" .

### g_lms_lockTeams

Purpose: enable/disable locked teams during match play

Default: 0

How to use: Description g_lms_lockTeams enables or disables locked teams during match play. When enabled, the teams are locked once match play begins and new players may not join. This value is in effect only when LMS gametype is enabled using .

### g_lms_matchlimit

Purpose: set maximum number of matches to play before nextmap

Default: 2

How to use: Description g_lms_matchlimit sets the maximum number of matches to play before moving on to the next map in rotation. This value is in effect only when LMS gametype is enabled using .

### g_lms_roundlimit

Purpose: set maximum number of rounds to play before match ends

Default: 3

How to use: Description g_lms_roundlimit sets the maximum number of rounds for a single matchup between teams. A team is considered to win a match when more than 50% of num rounds are won. The value of num should always be an odd number. This value is in effect only when LMS gametype is enabled using .

### g_lms_teamForceBalance

Purpose: enable/disable passive team balancing

Default: 1

How to use: Description g_lms_teamForceBalance enables or disables whether the game will prevent new players from joining the team with more players than the other. This value is in effect only when LMS gametype is enabled using .

### g_log

Purpose: set game log output file

Default: ""

How to use: Description g_log sets the game log output file. This file contains time-stamped information from the game. A value of "" will disable this functionality.

### g_logOptions

Purpose: set bitflags for log options

Default: 0

How to use: Description g_logOptions sets bitflags for log options. This setting only applies to when enabled.

### g_loseSpreeLevels

Purpose: set losing spree XP milestones

Default: "10 20 30 0 0 0"

How to use: Description g_loseSpreeLevels sets the XP milestones at which losing spree levels are triggered. The number of levels if fixed at 6 and all levels must be specified or the setting will be ignored.

### g_mapConfigs

Purpose: set directory for map-specific configuration files

Default: ""

How to use: Description g_mapConfigs sets the directory for map-specific configuration files. If dir has a value, the following procedure is followed at every map load: execute dir /default.cfg execute dir / MAPNAME .cfg (eg. dir / fueldump .cfg )

### g_maxGameClients

Purpose: sets the maximum number of players that can be in the game at one time

Default: 0

How to use: Description g_maxGameClients sets the maximum number of players that can be in the game at one time. If this number is reached, new players will be forced into spectator. Setting this to 0 disables this feature.

### g_maxlives

Purpose: sets maximum number of lives for all players

Default: 0

How to use: Description g_maxlives sets maximum number of lives for all players. Setting num to 0 disables max lives enforcement and allows unlimited lives. This cvar supercedes and .

### g_maxlivesRespawnPenalty

Purpose: sets the penalty for a player after their lives have run out

Default: 0

How to use: Description g_maxlivesRespawnPenalty sets the penalty for a player after their lives have run out. num is the number of spawns the player must miss to respawn again.

### g_moverScale

Purpose: adjusts the speed of movers

Default: 1.0

How to use: Description g_moverScale adjusts the speed of movers. This cvar is the factor to speed up movers. Thus, 1.0 is the default speed, anything less than 1.0 slows movers down, and anything above speeds them up. Examples of movers are tanks and tugs, and usually include anything that moves in a map.

### g_movespeed

Purpose: sets the movement speed of players

Default: 76

How to use: Description g_movespeed sets the movement speed of players.

### g_muteTime

Purpose: specifies how long a mute should last

Default: 0

How to use: Description g_muteTime specifies how long a mute should last. period set to 0 makes mutes permanent (until they are unmuted), while any value above sets the amount of time the player is muted. For convenience you may specify { days, hours, minutes, seconds } using their respective suffixes { d, h, m, s }. For example, to specify 1 day plus 4 hours, the following are all equivalent: 1d4h 1d4h0m0s 100800s 100800

### g_packDistance

Purpose: sets the multiplier of throw distance for ammo and health packs

Default: 1

How to use: Description g_packDistance sets the multiplier of throw distance for ammo and health packs. The multiplier is used against etmain's throw distance. Higher num results in a farther throwing distance.

### g_password

Purpose: set password for connecting clients

Default: ""

How to use: Description g_password sets the password required for connecting clients. An empty value "" specifies that users may connect without a password and is typical for public servers.

### g_redlimbotime

Purpose: the amount of time between Axis team respawns

Default: 30000

How to use: Description g_redlimbotime specifies the time interval in milliseconds between Axis respawns. This cvar is used for the actual calculations in-game and is latched, meaning it cannot be changed during a match. Mapscripts set this cvar, and the cvar overrides this as well. Consequently, should be used to set custom spawn times, and this cvar should not be used at all.

### g_reflectFriendlyFire

Purpose: sets the percentage of friendly fire to reflect to the attacker

Default: 100

How to use: Description g_reflectFriendlyFire sets the percentage of friendly fire to reflect to the attacker. This only works if reflected friendly fire damage is enabled.

### g_scriptDebugLevel

Purpose: enables script generated debug output

Default: 0

How to use: Description g_scriptDebugLevel enables script generated debug output. Setting this to 0 disables script debug output, and higher level settings generate more debug output.

### g_scriptName

Purpose: sets an alternative mapscript to use on a map

Default: ""

How to use: Description g_scriptName sets an alternative mapscript to use on a map. This is intended for development use only.

### g_shoutcastpassword

Purpose: set password for clients to use shoutcasting

Default: ""

How to use: Description g_shoutcastpassword sets the password required for clients to use shoutcasting. An empty value "" will disable shoutcasting.

### g_shove

Purpose: set player shoving distance

Default: 0

How to use: Description g_shove sets the distance a player is shoved. The amount specifies the distance a player is shoved and you should experiment with different values until obtaining the desired results. A value of 0 disables player shoving. A value of 100 might be a good starting point to start tuning this feature.

### g_slashKill

Purpose: set client /kill behavior mode

Default: 0

How to use: Description g_slashKill set client /kill command behavior mode.

### g_spawnInvul

Purpose: sets spawn invulnerability period for players

Default: 3

How to use: Description g_spawnInvul sets the invulnerability period in seconds for newly spawned players.

### g_spectator

Purpose: set bitflags for spectator actions

Default: 0

How to use: Description g_spectator sets bitflags controlling various spectator actions. Flags 4 and 8 are mutually exclusive,

### g_spectatorInactivity

Purpose: set spectator inactivity limit

Default: 0

How to use: Description g_spectatorInactivity sets the limit in seconds of spectator inactivity permitted before client is automatically kicked. A value of 0 disables this feature.

### g_speed

Purpose: set player baseline speed

Default: 320

How to use: Description g_speed sets the rate at which a player moves. This is the baseline speed for player movement which directly effects how fast a player moves when running, sprinting, walking, crouching, crawling, etc.

### g_teamDamageMinHits

Purpose: set friendly-fire tolerance minimum hits

Default: 6

How to use: Description g_teamDamageMinHits sets the minimum number of hits required before friendly-fire tolerance is in effect. This variable is only used when is enabled.

### g_teamDamageRestriction

Purpose: set friendly-fire tolerance percentage

Default: 0

How to use: Description g_teamDamageRestriction sets friendly-fire tolerance percentage. A player's friendly-fire is calculated as hits against friendlies as compared to total hits. A value of 1 to 100 inclusive will set the tolerance limit of fiendly-fire and when exceeded, the player will be kicked. A value of 0 disables this feature.

### g_userAlliedRespawnTime

Purpose: the amount of time between Allied team respawns

Default: 0

How to use: Description g_userAlliedRespawnTime specifies the time interval in seconds between Allied respawns. This cvar is used for custom spawn times -- that is, it overrides the time set in the map's script. It automatically updates the cvar accordingly.

### g_userAxisRespawnTime

Purpose: the amount of time between Axis team respawns

Default: 0

How to use: Description g_userAxisRespawnTime specifies the time interval in seconds between Axis respawns. This cvar is used for custom spawn times -- that is, it overrides the time set in the map's script. It automatically updates the cvar accordingly.

### g_voiceChatsAllowed

Purpose: set maximum number of voice chats per 30 second period

Default: 4

How to use: Description g_voiceChatsAllowed sets the maximum number of voice chats allowable over a 30 second period. A value of 0 disables voice chats.

### g_vulnerableWeapons

Purpose: set bitflags to enable missile-type weapon vulnerability

Default: 0

How to use: Description g_vulnerableWeapons sets bitflags to enable missile-type weapons vulnerability. When enabled, the projectile (or equivalent) to become vulnerable to bullet fire or splash damage.

### g_watermarkFadeAfter

Purpose: set amount of time before watermark begins to fade

Default: 60

How to use: Description g_watermarkFadeAfter sets the amount of time in seconds before the watermark begins to fade. Specify -1 to disable fading.

### g_watermarkFadeTime

Purpose: set amount of time to fade watermark

Default: 60

How to use: Description g_watermarkFadeTime sets the amount of time in seconds which it takes to fade a watermark.

### g_xpCap

Purpose: set XP-limit action

Default: 0

How to use: Description g_xpCap sets the action to take when is exceeded.

### g_xpMax

Purpose: set XP-limit amount

Default: 0

How to use: Description g_xpMax sets the XP-limit amount. A value of 0 will disable limiting. If a positive value, the server will take action when the limit is exceeded. The action is specified by .

### g_xpSave

Purpose: enable/disable XP-save feature

Default: 0

How to use: Description g_xpSave enables or disables XP-save functionality. If enabled, the server will save XP for up to the amount of time specified by .

### match_minplayers

Purpose: set minimum number of players required for match to begin

Default: 0

How to use: Description match_minplayers sets the minimum number of players required for match to begin.

### match_readypercent

Purpose: set percentage of players required to be ready

Default: 100

How to use: Description match_readypercent sets percentage of players required to be ready before match begins.

### match_timeoutcount

Purpose: set maximum number of times non-referees can pause the match

Default: 3

How to use: Description match_timeoutcount sets the maximum number of times non-referees can pause the match.

### match_timeoutlength

Purpose: set duration of player-timeout

Default: 180

How to use: Description match_timeoutlength sets duration of a player-timeout in seconds.

### refereePassword

Purpose: set password for client referee promotion

Default: ""

How to use: Description refereePassword sets the password required for clients to become match referees.

### server_motd0

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd0 sets the server message-of-the-day (line 0) for display in bottom-right corner of connecting splash-screen.

### server_motd1

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd1 sets the server message-of-the-day (line 1) for display in bottom-right corner of connecting splash-screen.

### server_motd2

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd2 sets the server message-of-the-day (line 2) for display in bottom-right corner of connecting splash-screen.

### server_motd3

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd3 sets the server message-of-the-day (line 3) for display in bottom-right corner of connecting splash-screen.

### server_motd4

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd4 sets the server message-of-the-day (line 4) for display in bottom-right corner of connecting splash-screen.

### server_motd5

Purpose: set server message-of-the-day

Default: ""

How to use: Description server_motd5 sets the server message-of-the-day (line 5) for display in bottom-right corner of connecting splash-screen.

### sv_maxclients

Purpose: set maximum number of connected clients

Default: 20

How to use: Description sv_maxclients sets the maximum number of connected clients. Clients exceeding num will typically get a server-full message.

### sv_maxRate

Purpose: set maximum network bandwidth per client

Default: 13000

How to use: Description sv_maxRate sets the maximum network bandwidth in bytes/s per client. This value applies to data sent in the server -> client direction.

### team_maxArtillery

Purpose: sets the maximum number of artillery or airstrikes per minute

Default: 6

How to use: Description team_maxArtillery sets the maximum number of artillery or airstrikes each team can have per minute. Setting num to 0 disables artillery and airstrikes altogether, and 1 through to 6 specifies the maximum number of concurrent airstrikes per minute allowed. Anything above 6 will have no effect.

### team_maxplayers

Purpose: sets maximum number of players per team

Default: 0

How to use: Description team_maxplayers sets the maximum number of players that can be on a team at one time. Setting num to 0 allows for unlimited players on each time, while 1 or higher specifies the maximum number of players per team.

### vote_limit

Purpose: set maximum number of times a vote may be called

Default: 5

How to use: Description vote_limit sets the maximum number of times any particular vote may be called in a match. The counter is reset at the start of every map load/init.

### vote_percent

Purpose: set percentage of votes required for it to pass

Default: 50

How to use: Description vote_percent sets the percentage of votes required for a vote-in-progress to pass.

