#include "World.h"

int main()
{
    World world;

    auto lastTime = std::chrono::steady_clock::now();
    std::chrono::duration<float> dt = std::chrono::steady_clock::now() - lastTime; 
    while (true)
    {
        world.Update(dt.count());
        dt = std::chrono::steady_clock::now() - lastTime; 
    }

    // while (window.isOpen())
    // {

    // }
}