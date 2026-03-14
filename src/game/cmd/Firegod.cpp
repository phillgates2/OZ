#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Firegod::Firegod()
    : AbstractBuiltin( "firegod" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << _ovalue( "on|off" );
    __descr << "Toggle god mode on a target player.";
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

    if (txt._args.size() == 3) {
        const string mode = str::toLower( txt._args[2] );
        if (mode == "on" || mode == "1")
            target->gentity.flags |= FL_GODMODE;
        else if (mode == "off" || mode == "0")
            target->gentity.flags &= ~FL_GODMODE;
        else
            target->gentity.flags ^= FL_GODMODE;
    }
    else {
        target->gentity.flags ^= FL_GODMODE;
    }

    const bool enabled = !!(target->gentity.flags & FL_GODMODE);

    Buffer buf;
    buf << _name << ": " << xvalue( target->gentity.client->pers.netname ) << " is now " << xvalue( enabled ? "invincible" : "mortal" ) << '.';
    printChat( NULL, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
