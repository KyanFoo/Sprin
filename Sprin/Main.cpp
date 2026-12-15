#include "cprocessing.h"
#include "MainEnvironment.h"

int main(void)
{
	CP_System_SetWindowSize(900, 1500);
	CP_Engine_SetNextGameState(Main_Init, Main_Update, Main_Exit);
	CP_Engine_Run(0);
	return 0;
}
