#ifdef WIN32
#include <windows.h>

//-------- Точка входа ---------------------------------------------------------
int WINAPI DllEntryPoint(HINSTANCE hinst, unsigned long reason, void* lpReserved)
{
    return 1;
}
#endif