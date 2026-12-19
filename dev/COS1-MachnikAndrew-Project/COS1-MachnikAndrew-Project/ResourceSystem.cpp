#include "ResourceSystem.h"
#include "World.h"
#include <cmath>
#include <random>

// Initialize resource system
ResourceSystem::ResourceSystem()
{
    Reset();
}

// Reset starting resources
void ResourceSystem::Reset()
{
    food = 50;
    wood = 20;
    stone = 10;

    // Initialize resource storage capacity
    foodCapacity = 500;
    woodCapacity = 250;
    stoneCapacity = 250;

    // Initialize previous stats
    RecordTurnStatistics();
}

// Record previous turn statistics
void ResourceSystem::RecordTurnStatistics()
{
    previousFood = food;
    previousWood = wood;
    previousStone = stone;
}

// Calculate resource storage capacity
void ResourceSystem::UpdateCapacity(int warehouses)
{
    foodCapacity = 500 + warehouses * 250;
    woodCapacity = 250 + warehouses * 150;
    stoneCapacity = 250 + warehouses * 150;
}

// Gather resources
void ResourceSystem::GatherResources(
    const World& world, int population,
    int farms, int lumberMills, int quarries)
{
    // Count available terrain
    int grassland = world.CountTerrain(Terrain::Grassland);
    int forest = world.CountTerrain(Terrain::Forest);
    int water = world.CountTerrain(Terrain::Water);
    int mountain = world.CountTerrain(Terrain::Mountain);

    // Calculate terrain density
    int totalTiles = world.GetTotalTiles();

    if (totalTiles <= 0)
        return;

    double grasslandDensity =
        static_cast<double>(grassland) / totalTiles;

    double forestDensity =
        static_cast<double>(forest) / totalTiles;

    double waterDensity =
        static_cast<double>(water) / totalTiles;

    double mountainDensity =
        static_cast<double>(mountain) / totalTiles;

    // Resource production
    static std::random_device rd;
    static std::mt19937 generator(rd());

    std::uniform_int_distribution<int> harvest(50, 150);

    // Population-based gathering limits
    int foodLimit = (population + 1) / 2;
    int woodLimit = population / 2;
    int stoneLimit = population / 3;

    // Density-based resource production
    int foodProduction = static_cast<int>(
        population * (grasslandDensity * 0.4 +
            waterDensity * 0.6));

    int woodProduction = static_cast<int>(
        population * forestDensity * 4.0);

    int stoneProduction = static_cast<int>(
        population * mountainDensity * 5.0);

    // Limit production per population
    if (foodProduction > foodLimit)
        foodProduction = foodLimit;

    if (woodProduction > woodLimit)
        woodProduction = woodLimit;

    if (stoneProduction > stoneLimit)
        stoneProduction = stoneLimit;

    // Terrain-based production limits
    int foodTerrainLimit = grassland * 2 + water * 3;
    int woodTerrainLimit = forest * 4;
    int stoneTerrainLimit = mountain * 5;

    // Random resource production
    foodProduction = static_cast<int>(
        foodProduction * (harvest(generator) / 100.0));

    woodProduction = static_cast<int>(
        woodProduction * (harvest(generator) / 100.0));

    stoneProduction = static_cast<int>(
        stoneProduction * (harvest(generator) / 100.0));

    // Limit production per population
    if (foodProduction > foodLimit)
        foodProduction = foodLimit;

    if (woodProduction > woodLimit)
        woodProduction = woodLimit;

    if (stoneProduction > stoneLimit)
        stoneProduction = stoneLimit;

    // Limit production per terrain
    if (foodProduction > foodTerrainLimit)
        foodProduction = foodTerrainLimit;

    if (woodProduction > woodTerrainLimit)
        woodProduction = woodTerrainLimit;

    if (stoneProduction > stoneTerrainLimit)
        stoneProduction = stoneTerrainLimit;

    // Resource building production bonuses
    foodProduction += farms * 3;
    woodProduction += lumberMills * 8;
    stoneProduction += quarries * 6;

    // Gathered resources
    food += foodProduction;
    wood += woodProduction;
    stone += stoneProduction;
}

// Resource consumption
void ResourceSystem::ConsumeResources(
    int population, int militaryUnits)
{
    // Calculate combined population
    int totalPopulation = population + militaryUnits;

    // Calculate food consumption
    int foodConsumption = static_cast<int>(
        std::round(totalPopulation * 0.25));

    // Minimum food consumption
    if (totalPopulation > 0 && foodConsumption == 0)
    {
        foodConsumption = 1;
    }

    // Consume resources
    food -= foodConsumption;
    wood -= population / 5;

    // Prevent negative wood and stone
    if (wood < 0)
        wood = 0;

    if (stone < 0)
        stone = 0;
}

// Limit stored resources
void ResourceSystem::LimitResources(
    std::vector<std::string>& turnEvents)
{
    if (food > foodCapacity)
    {
        food = foodCapacity;

        turnEvents.push_back(
            "Food storage capacity reached.");
    }

    if (wood > woodCapacity)
    {
        wood = woodCapacity;

        turnEvents.push_back(
            "Wood storage capacity reached.");
    }

    if (stone > stoneCapacity)
    {
        stone = stoneCapacity;

        turnEvents.push_back(
            "Stone storage capacity reached.");
    }
}

// Resource access
int ResourceSystem::GetFood() const
{
    return food;
}

int ResourceSystem::GetWood() const
{
    return wood;
}

int ResourceSystem::GetStone() const
{
    return stone;
}

// Storage capacity access
int ResourceSystem::GetFoodCapacity() const
{
    return foodCapacity;
}

int ResourceSystem::GetWoodCapacity() const
{
    return woodCapacity;
}

int ResourceSystem::GetStoneCapacity() const
{
    return stoneCapacity;
}

// Previous turn access
int ResourceSystem::GetPreviousFood() const
{
    return previousFood;
}

int ResourceSystem::GetPreviousWood() const
{
    return previousWood;
}

int ResourceSystem::GetPreviousStone() const
{
    return previousStone;
}

// Modify food
void ResourceSystem::ModifyFood(int amount)
{
    food += amount;

    if (food < 0)
        food = 0;

    if (food > foodCapacity)
        food = foodCapacity;
}

// Modify wood
void ResourceSystem::ModifyWood(int amount)
{
    wood += amount;

    if (wood < 0)
        wood = 0;

    if (wood > woodCapacity)
        wood = woodCapacity;
}

// Modify stone
void ResourceSystem::ModifyStone(int amount)
{
    stone += amount;

    if (stone < 0)
        stone = 0;

    if (stone > stoneCapacity)
        stone = stoneCapacity;
}

// Construction resource costs
void ResourceSystem::SpendWood(int amount)
{
    if (amount > 0 && wood >= amount)
        wood -= amount;
}

void ResourceSystem::SpendStone(int amount)
{
    if (amount > 0 && stone >= amount)
        stone -= amount;
}