# PeruchoEngine

This is a personal video game engine and editor project that I'm working on to improve my C++ skills. Right now, it uses raylib for rendering, but I'm planning to replace it with my own rendering pipeline in the future.

The project is divided into four parts:
- PeruchoEngine: The game engine, with the ECS rendering and update logic, the component code and the scene manager. It's compiled into a DLL.
- PeruchoEditor: The engine's editor. It's made using Dear ImGui and allows you to create scenes and entities, place entities in the world, change their values and simulate the game through the viewport. Right now, you have to access it through the Visual Studio solution, but I'm working on an editor build.
- GameExe: This project will be used to create the games executable for shipping.
