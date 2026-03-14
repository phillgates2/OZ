#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Cvarset::Cvarset()
    : AbstractBuiltin( "cvarset" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << xvalue( "CVAR" ) << ' ' << xvalue( "VALUE" );
    __descr << "Set a client cvar on a target player.";
}

///////////////////////////////////////////////////////////////////////////////

Cvarset::~Cvarset()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Cvarset::doExecute( Context& txt )
{
    if (txt._args.size() < 4)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    string value;
    str::concatArgs( txt._args, value, 3 );

    trap_SendServerCommand( target->slot, va( "cvarset %s %s", txt._args[2].c_str(), value.c_str() ) );

    Buffer buf;
    buf << _name << ": " << xvalue( target->gentity.client->pers.netname ) << ' ' << xvalue( txt._args[2] ) << " = " << xvalue( value );
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
