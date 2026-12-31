#include "PEngine.h"
#include "PLoader.h"
#include <raylib.h>

int main() 
{
	if (!PLoader::GetInstance().LoadModule("PGame.dll"))
	{
		return -1;
	}

	PEngine& engine = PEngine::GetInstance();
	engine.Start();

	while (engine.WindowState()) {
		engine.Update();

		engine.Render();
	}

	return 0;
}