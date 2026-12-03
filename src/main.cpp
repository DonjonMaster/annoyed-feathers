#include "raylib.h"
#include "resource_dir.h"

#include "SiegeLabCore/Gameplay/Game/GameController.h"

int main()
{
  SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
  InitWindow(1600, 900, "Annoyed Feathers");
  SearchAndSetResourceDir("resources");
  
  cyclone::setSleepEpsilon(0.8);
  
  GameController* game_controller = GameController::GetInstance();
  game_controller->Init();
  game_controller->Run();
  game_controller->Destroy();
  
  CloseWindow();
  return 0;
}
