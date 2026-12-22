// versus_stlport_lock.h -- the spin lock of the STLport library the ubi.com library is built with

#ifndef VERSUS_STLPORT_LOCK_H
#define VERSUS_STLPORT_LOCK_H

typedef unsigned int size_t;

extern "C" __declspec( dllimport ) long __stdcall InterlockedExchange( long* Target, long Value );
extern "C" __declspec( dllimport ) void __stdcall Sleep( unsigned long Milliseconds );

// Written after STLport 4.5; the namespace is the one the type information of the image names.
namespace _STL {
    // _STL_mutex_spin: how a thread waits for a lock word. It spins first, for longer when
    // spinning has worked before, and then sleeps for longer and longer.
    template <int Instance>
    struct _STL_mutex_spin {
        enum { __low_max = 30, __high_max = 1000 };

        static unsigned __max;
        static unsigned __last;

        static void __cdecl _M_do_lock( volatile long* Lock );
        static void __cdecl _S_nsec_sleep( int LogNanoseconds );
    };

    template <int Instance>
    inline void __cdecl _STL_mutex_spin<Instance>::_S_nsec_sleep( int LogNanoseconds )
    {
        if ( LogNanoseconds <= 20 ) {
            Sleep( 1 );
        } else {
            Sleep( 1 << ( LogNanoseconds - 20 ) );
        }
    }

    template <int Instance>
    inline void __cdecl _STL_mutex_spin<Instance>::_M_do_lock( volatile long* Lock )
    {
        if ( InterlockedExchange( (long*)Lock, 1 ) ) {
            unsigned SpinMax = _STL_mutex_spin<0>::__max;
            unsigned LastSpins = _STL_mutex_spin<0>::__last;
            // The multiplications only pass the time; volatile keeps them.
            volatile unsigned Junk = 17;
            unsigned i;

            for ( i = 0; i < SpinMax; ++i ) {
                if ( i < LastSpins / 2 || *Lock ) {
                    Junk *= Junk;
                    Junk *= Junk;
                    Junk *= Junk;
                    Junk *= Junk;
                } else {
                    if ( !InterlockedExchange( (long*)Lock, 1 ) ) {
                        _STL_mutex_spin<0>::__last = i;
                        _STL_mutex_spin<0>::__max = _STL_mutex_spin<0>::__high_max;
                        return;
                    }
                }
            }
            _STL_mutex_spin<0>::__max = _STL_mutex_spin<0>::__low_max;
            for ( i = 0;; ++i ) {
                int LogNanoseconds = i + 6;

                if ( LogNanoseconds > 27 ) {
                    LogNanoseconds = 27;
                }
                if ( !InterlockedExchange( (long*)Lock, 1 ) ) {
                    return;
                }
                _S_nsec_sleep( LogNanoseconds );
            }
        }
    }

    // _STL_mutex_base: a lock word, held while it is not zero.
    struct _STL_mutex_base {
        volatile long _M_lock;

        void _M_acquire_lock()
        {
            _STL_mutex_spin<0>::_M_do_lock( &_M_lock );
        }

        void _M_release_lock()
        {
            volatile long* Lock = &_M_lock;

            *Lock = 0;
        }
    };
}

#endif
