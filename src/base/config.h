#ifndef BASE_CONFIG_H
#define BASE_CONFIG_H

///////////////////////////////////////////////////////////////////////////////

#if defined( OZBUILD220_LINUX )
#    include <base/linux/public.h>
#elif defined( OZBUILD220_LINUX64 )
#    include <base/linux/public.h>
#elif defined( OZBUILD220_MINGW )
#    include <base/mingw/public.h>
#elif defined( OZBUILD220_MINGW64 )
#    include <base/mingw/public.h>
#elif defined( OZBUILD220_OSX )
#    include <base/osx/public.h>
#elif defined( OZBUILD220_WINDOWS )
#    include <base/windows/public.h>
#else
#    error "OZBUILD220 platform is not defined."
#endif

///////////////////////////////////////////////////////////////////////////////

#if defined( __i386__ )
#    define OZBUILD220_LITTLE_ENDIAN
#elif  defined( __ppc__ )
#    define OZBUILD220_BIG_ENDIAN
#else
#    define OZBUILD220_LITTLE_ENDIAN
#endif

///////////////////////////////////////////////////////////////////////////////

#if defined( __GNUC__ )
#    define OZBUILD220_FUNCTION __PRETTY_FUNCTION__
#elif defined( _MSC_VER )
#    define OZBUILD220_FUNCTION __FUNCTION__
#else
#    define OZBUILD220_FUNCTION __FUNCTION__
#endif

///////////////////////////////////////////////////////////////////////////////

#define USE_MDXFILE

///////////////////////////////////////////////////////////////////////////////

#endif // BASE_CONFIG_H
