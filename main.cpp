#include <stdlib.h>
#include <Windows.h>

int main()
{
    PlaySound("assets\\g0001.wav", GetModuleHandle(NULL), SND_FILENAME);
    return EXIT_SUCCESS;
}
