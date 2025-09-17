-- enemy_logic.lua
-- This script contains the logic for deciding when to spawn enemies.

EnemyLogic = {
    timeSinceLastSpawn = 0.0
}

function EnemyLogic.UpdateSpawner(deltaTime, currentEntityCount)
    EnemyLogic.timeSinceLastSpawn = EnemyLogic.timeSinceLastSpawn + deltaTime

    local config = EnemyConfig

    -- Check if it's time to spawn a new enemy and if we're under the limit
    if EnemyLogic.timeSinceLastSpawn >= config.spawnInterval and currentEntityCount < config.maxCount then
        -- Call back into the C++ Game instance to perform the spawn
        GameInstance:spawnEnemy(math.random(50, 750), 50)
        EnemyLogic.timeSinceLastSpawn = 0.0
    end
end
