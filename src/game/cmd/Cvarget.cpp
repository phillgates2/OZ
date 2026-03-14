#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Cvarget::Cvarget()
    : AbstractBuiltin( "cvarget" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << xvalue( "CVAR" );
    __descr << "Request a client cvar value from a target player.";
}

///////////////////////////////////////////////////////////////////////////////

Cvarget::~Cvarget()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Cvarget::doExecute( Context& txt )
{
    if (txt._args.size() != 3)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    const int callerSlot = txt._client ? txt._client->slot : -1;
    trap_SendServerCommand( target->slot, va( "cvarget %d %s", callerSlot, txt._args[2].c_str() ) );

    Buffer buf;
    buf << _name << ": request sent to " << xvalue( target->gentity.client->pers.netname ) << '.';
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
