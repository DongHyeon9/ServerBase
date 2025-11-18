#pragma once

#define BIND(func, ...) std::bind(func, ##__VA_ARGS__)

#pragma region 디버깅용

#define TEXT(quote) __TEXT(quote)

#ifdef _DEBUG
#ifdef UNICODE

#define __TEXT(quote) L##quote
#define LOG_LINE std::wcout << __FUNCTION__ << "(" << __LINE__ << ")";
#define LOG(str, ...) {LockGuard<Mutex> lock{logMtx}; LOG_LINE; wprintf_s(TEXT(str), ##__VA_ARGS__);std::wcout << std::endl;}
#define NATIVE_LOG(str, ...) {LockGuard<Mutex> lock{logMtx}; wprintf_s(TEXT(str), ##__VA_ARGS__); std::wcout << std::endl; }

#else

#define __TEXT(quote) quote
#define LOG_LINE std::cout << __FUNCTION__ << "(" << __LINE__ << ")";
#define LOG(str, ...) {LockGuard<Mutex> lock{logMtx};LOG_LINE; printf_s(str, ##__VA_ARGS__);std::cout <<std::endl;}
#define NATIVE_LOG(str, ...) {LockGuard<Mutex> lock{logMtx};printf_s(str, ##__VA_ARGS__);std::cout <<std::endl;}

#endif	//UNICODE

#else
#define LOG_LINE ((void)0)
#define LOG(str,...) ((void)0)
#define NATIVE_LOG(str, ...) ((void)0)

#endif	//_DEBUG

#define WARNING(exp,str) if(!(exp)){LOG(str);}
#define CHECK(expr)							\
if(!(expr)){								\
	uint32* crash = nullptr;				\
	__analysis_assume(crash != nullptr);	\
	*crash = 0xDEADBEEF;					\
}

#pragma endregion 디버깅용

#pragma region 함수 동작 변경

#ifdef _DEBUG

#define ALLOCATE(size) BaseAllocator::Allocate(size)
#define RELEASE(ptr) BaseAllocator::Release(ptr)

#else

#define ALLOCATE(size) BaseAllocator::Allocate(size)
#define RELEASE(ptr) BaseAllocator::Release(ptr)

#endif

#pragma endregion