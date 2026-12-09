// A program built with gcc 14 or newer calls __cxa_call_terminate() (from a noexcept function that an exception leaves), and
// the call asks for CXXABI_1.3.15 of libstdc++. A stock Haiku has the runtime of gcc 13, which stops at CXXABI_1.3.14, so such
// a program does not even start there ("version CXXABI_1.3.15 not found"). This is what libstdc++'s own function does, put in
// the program so that the call is not tied to that version.
#if defined(__HAIKU__) && defined(__x86_64__)
#include <cxxabi.h>
#include <exception>

extern "C" void __cxa_call_terminate(void* exceptionObject) noexcept
{
	if (exceptionObject != nullptr)
		__cxxabiv1::__cxa_begin_catch(exceptionObject);
	std::terminate();
}
#endif
