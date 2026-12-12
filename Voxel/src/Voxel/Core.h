#pragma once
// Please define the preprocessor macro VOXEL_PLATFORM_WINDOWS And VOXEL_BUILD_DLL in the project properties under C/C++ -> Preprocessor -> Preprocessor Definitions. 
// This will ensure that the code is only compiled on Windows platforms.
#ifdef VOXEL_PLATFORM_WINDOWS
	#ifdef VOXEL_BUILD_DLL
		#define VOXEL_API __declspec(dllexport)
	#else
		#define VOXEL_API __declspec(dllimport)
	#endif
#else
	#error VOXEL_API Supports Windows for now!
#endif
// DOUBTS:
// 1. Whats a Preprocessor?
// 2. How does Compiler knows value of VOXEL_PLATFORM_WINDOWS & VOXEL_BUILD_DLL. Then decide value of VOXEL_API?
// 3. Whats the reason for not defining VOXEL_BUILD_DLL in the Application Project?
// 4. Does Compiler compiles .h or .hpp files in .obj?
// 5. How does Linking Issue arise?
//
// After the Logging Video https://www.youtube.com/watch?v=dZr-53LAlOw&list=PLlrATfBNZ98dC-V-N3m0Go4deliWHPFwT&index=6
// I learnt that the VOXEL_BUILD_DLL must'nt be defined as a preprocessor in the SandBox Project. 
// As look the preprocessor passes /D VOXEL_BUILD_DLL then it will make the value 1 so if VOXEL_BUILD_DLL will become true
// Hence VOXEL_API will be defined as __declspec(dllexport) in the SandBox Project. So Sandbox wont be able to import.
// 2>         SandBox.obj : error LNK2001: unresolved external symbol "private: static class std::shared_ptr<class spdlog::logger> Voxel::Log::s_CoreLogger" (?s_CoreLogger@Log@Voxel@@0V?$shared_ptr@Vlogger@spdlog@@@std@@A)
// 2>	      SandBox.obj : error LNK2001 : unresolved external symbol "private: static class std::shared_ptr<class spdlog::logger> Voxel::Log::s_ClientLogger" (? s_ClientLogger@Log@Voxel@@0V ? $shared_ptr@Vlogger@spdlog@@@std@@A)
// So this error means that 
// . So It causes unlinked errors.
// Reason: The Application will export the log class hence not importing the loggers that are s_ClientLogger and s_CoreLogger.

// SYMBOLS And Others
/*
Let's keep this extremely simple. There are two concepts: **symbol** and **extern**.

## **1. Symbols: Quick notes**

A **symbol** is an identifier the compiler tracks.

Examples:

- Function: `Run()`
- Variable: `health`
- Class: `Application`

An **external symbol reference** means the current `.obj` needs a definition from somewhere else.

## **2. What does&#x20;**`extern`**&#x20;actually do?**

Imagine you have two files.

**x.cpp**

```
extern float y;

void Run();

int main()
{
	y = 10.5f;
	Run();
}
```

**y.cpp**

```
float y = 5.0f;

void Run()
{
	// Function implementation
}
```

### **What happens?**

1. In `x.cpp`, `extern float y` tells the compiler that `y` is defined elsewhere.
2. `void Run();` declares that the function exists. For functions, `extern` is implicit by default.
3. The compiler compiles both `.cpp` files separately.
4. `x.cpp` produces `x.obj`, containing external references to `y` and `Run()`.
5. `y.cpp` produces `y.obj`, containing their definitions.
6. The linker matches the references with the definitions.

**x.obj**

References: `y`, `Run()`

**Linker**

**y.obj**

Definitions: `y`, `Run()`

Successfully linked

### **What if you don't define&#x20;**`Run()`**&#x20;or&#x20;**`y`**?**

The linker reports an **unresolved external symbol** error.

### **Remember this:**

- `extern float y;` = Declaration of a variable defined elsewhere.
- `float y = 5.0f;` = Definition of that variable.
- `void Run();` = Function declaration. `extern` is implicit.
- `void Run() {}` = Function definition.

**The compiler trusts the declaration. The linker checks whether the actual definition exists.**

That's the entire idea.
*/