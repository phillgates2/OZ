#include <bgame/impl.h>
#include <game/cmd/Pconexec.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Pconexec::Pconexec()
    : AbstractBuiltin( "pconexec" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << xvalue( "COMMAND" ) << ' ' << _ovalue( "ARG" );
    __descr << "Execute command in player console.";
}

///////////////////////////////////////////////////////////////////////////////

Pconexec::~Pconexec()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Pconexec::doExecute( Context& txt )
{
    if (txt._args.size() < 3)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    string argument;
    if (txt._args.size() > 3)
        str::concatArgs( txt._args, argument, 3 );

    trap_SendServerCommand( target->slot, va( "pconexec %s %s", txt._args[2].c_str(), argument.c_str() ) );

    Buffer buf;
    buf << _name << ": sent to " << xvalue( target->gentity.client->pers.netname ) << " -> " << xvalue( txt._args[2] );
    if (!argument.empty())
        buf << ' ' << xvalue( argument );
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
