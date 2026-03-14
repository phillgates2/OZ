#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

namespace {
    bool giveToClient( Client& target, const string& item, int amount )
    {
        if (item == "xp") {
            const int xp = amount ? amount : 100;
            for (int i = 0; i < SK_NUM_SKILLS; i++) {
                const skillType_t sk = (skillType_t)i;
                G_AddSkillPoints( &target.gentity, sk, xp );
                G_DebugAddSkillPoints( &target.gentity, sk, xp, "admin give skill" );
            }
            return true;
        }

        if (item == "skill") {
            if (amount >= 0 && amount < SK_NUM_SKILLS) {
                const skillType_t sk = (skillType_t)amount;
                int bump = 20;
                if (target.gentity.client->sess.skill[sk] < NUM_SKILL_LEVELS-1)
                    bump = int( skillLevels[sk][target.gentity.client->sess.skill[sk] + 1] - target.gentity.client->sess.skillpoints[sk] );
                G_AddSkillPoints( &target.gentity, sk, bump );
                G_DebugAddSkillPoints( &target.gentity, sk, bump, "admin give skill" );
            }
            else {
                for (int i = 0; i < SK_NUM_SKILLS; i++) {
                    const skillType_t sk = (skillType_t)i;
                    int bump = 20;
                    if (target.gentity.client->sess.skill[sk] < NUM_SKILL_LEVELS-1)
                        bump = int( skillLevels[sk][target.gentity.client->sess.skill[sk] + 1] - target.gentity.client->sess.skillpoints[sk] );
                    G_AddSkillPoints( &target.gentity, sk, bump );
                    G_DebugAddSkillPoints( &target.gentity, sk, bump, "admin give skill" );
                }
            }
            return true;
        }

        if (item == "medal") {
            for (int i = 0; i < SK_NUM_SKILLS; i++) {
                if (!target.gentity.client->sess.medals[i])
                    target.gentity.client->sess.medals[i] = 1;
            }
            ClientUserinfoChanged( target.slot );
            return true;
        }

        const bool all = (item == "all");

        if (all || item == "health") {
            if (amount)
                target.gentity.health += amount;
            else
                target.gentity.health = target.gentity.client->ps.stats[STAT_MAX_HEALTH];
        }

        if (all || item == "weapons") {
            for (int i = 0; i < WP_NUM_WEAPONS; i++) {
                if (BG_WeaponInWolfMP( i ))
                    COM_BitSet( target.gentity.client->ps.weapons, i );
            }
        }

        if (all || item == "ammo") {
            if (amount) {
                if (target.gentity.client->ps.weapon && target.gentity.client->ps.weapon != WP_SATCHEL && target.gentity.client->ps.weapon != WP_SATCHEL_DET)
                    Add_Ammo( &target.gentity, target.gentity.client->ps.weapon, amount, qtrue );
            }
            else {
                for (int i = 1; i < WP_NUM_WEAPONS; i++) {
                    if (COM_BitCheck( target.gentity.client->ps.weapons, i ) && i != WP_SATCHEL && i != WP_SATCHEL_DET)
                        Add_Ammo( &target.gentity, i, 9999, qtrue );
                }
            }
        }

        if (item == "allammo") {
            for (int i = 1; i < WP_NUM_WEAPONS; i++)
                Add_Ammo( &target.gentity, i, amount, qtrue );
        }

        if (all || item == "keys")
            target.gentity.client->ps.stats[STAT_KEYS] = (1 << KEY_NUM_KEYS) - 2;

        return all || item == "health" || item == "weapons" || item == "ammo" || item == "allammo" || item == "keys";
    }
} // namespace anonymous

///////////////////////////////////////////////////////////////////////////////

Give::Give()
    : AbstractBuiltin( "give" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << xvalue( "ITEM" ) << ' ' << _ovalue( "ARG" );
    __descr << "Give a player an item, ammo, health, weapons, keys, medal, xp, or skill bump.";
}

///////////////////////////////////////////////////////////////////////////////

Give::~Give()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Give::doExecute( Context& txt )
{
    if (level.intermissiontime) {
        txt._ebuf << "Not allowed during intermission.";
        return PA_ERROR;
    }

    if (txt._args.size() < 3)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    if (isNotOnTeamError( *target, txt ))
        return PA_ERROR;

    const string item = str::toLower( txt._args[2] );

    int amount = 0;
    if (txt._args.size() > 3)
        amount = atoi( txt._args[3].c_str() );

    if (!giveToClient( *target, item, amount )) {
        txt._ebuf << "Unsupported give item: " << xvalue( item );
        return PA_ERROR;
    }

    const User& targetUser = *connectedUsers[target->slot];
    Buffer buf;
    if (txt._client && txt._client->slot == target->slot)
        buf << _name << ": " << xvalue( targetUser.namex ) << " gave " << xvalue( item ) << " to self.";
    else
        buf << _name << ": " << xvalue( targetUser.namex ) << " received " << xvalue( item ) << '.';

    printChat( NULL, buf, true );
    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
