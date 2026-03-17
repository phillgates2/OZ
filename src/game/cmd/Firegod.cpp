#include <bgame/impl.h>
#include <game/cmd/Firegod.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Firegod::Firegod()
    : AbstractBuiltin( "firegod" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << _ovalue( "on|off" );
    __descr << "God-mode set player on fire (on/off).";
}

///////////////////////////////////////////////////////////////////////////////

Firegod::~Firegod()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Firegod::doExecute( Context& txt )
{
    if (txt._args.size() < 2 || txt._args.size() > 3)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    if (isNotOnTeamError( *target, txt ))
        return PA_ERROR;

    if (isDeadError( *target, txt ))
        return PA_ERROR;

    qboolean fireOn = qfalse;
    if (txt._args.size() == 3) {
        const string mode = str::toLower( txt._args[2] );
        fireOn = (mode == "on" || mode == "1") ? qtrue : qfalse;
    }
    else {
        fireOn = target->gentity.takedamage ? qtrue : qfalse;
    }

    if (fireOn) {
        target->gentity.flags |= FL_GODMODE;
        G_BurnMeGood( &target->gentity, &target->gentity, NULL );
    }
    else {
        target->gentity.flags &= ~FL_GODMODE;
    }

    Buffer buf;
    buf << _name << ": " << xvalue( target->gentity.client->pers.netname )
        << (fireOn ? " set to fire-god mode." : " fire-god mode disabled.");
    printChat( NULL, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
