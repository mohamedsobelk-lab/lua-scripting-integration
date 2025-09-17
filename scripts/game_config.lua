-- game_config.lua
-- This file is read by the C++ engine and controls core game parameters.
-- Designers can tweak these values without recompiling the C++ code.

GameConfig = {
    message = "Hello from Lua! Modify this text and enemy spawn rates live!",
    version = 1.1
}

PlayerConfig = {
    speed = 200.0,
    jumpForce = -500.0, -- 300.0 --500.0 -- Negative Y is up in SFML -- Adjust this as needed -- Make jumping powerful: Change PlayerConfig.jumpForce from -500.0 to -1200.0

    -- A function that modifies the C++ MovementComponent
    ApplyJump = function(movementComp)
    -- ApplyJump = function()
        print("Lua is trying to appliy a jump force")
        print("movementComp.jumpForce is " .. movementComp.jumpForce)

        -- Use the custom property instead of direct vector access
        print("Velocity Y before: " .. movementComp.velocityY)

        movementComp.velocityY = movementComp.jumpForce

        print("Velocity Y after: " .. movementComp.velocityY)

        print("Lua applied a jump force of: " .. movementComp.jumpForce)
    end
}

EnemyConfig = {
    speed = 75.0,
    spawnInterval = 2.0, -- seconds -- Increase difficulty: Change EnemyConfig.spawnInterval from 2.0 to 0.5 to make enemies spawn much faster
    maxCount = 10
}

PhysicsConfig = {
    -- gravity = 980.0  -- This is TOO HIGH - simulates real Earth gravity
    gravity = 50.0  -- Much lighter gravity for gameplay
}
