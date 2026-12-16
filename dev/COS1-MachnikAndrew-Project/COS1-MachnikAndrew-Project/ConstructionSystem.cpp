#include "ConstructionSystem.h"
#include "ResourceSystem.h"
#include "World.h"

// Initialize construction system
ConstructionSystem::ConstructionSystem()
{
    Reset();
}

// Reset construction statistics
void ConstructionSystem::Reset()
{
    // Initialize housing
    houses = 0;
    housingCapacity = 20;
    constructionActive = false;

    // Initialize resource buildings
    farms = 0;
    lumberMills = 0;
    quarries = 0;
    warehouses = 0;
}

// Update building statistics
void ConstructionSystem::UpdateBuildingStatistics(
    const World& world, int ownerID,
    std::vector<std::string>& turnEvents)
{
    // Count completed houses
    int completedHouses =
        world.CountBuildings(ownerID, Building::House);

    if (completedHouses > houses)
    {
        constructionActive = false;

        turnEvents.push_back(
            "House construction completed!");
    }

    houses = completedHouses;

    // Calculate housing capacity
    housingCapacity = 20 + houses * 10;

    // Count completed resource buildings
    int completedFarms =
        world.CountBuildings(ownerID, Building::Farm);

    int completedLumberMills =
        world.CountBuildings(ownerID, Building::LumberMill);

    int completedQuarries =
        world.CountBuildings(ownerID, Building::Quarry);

    int completedWarehouses =
        world.CountBuildings(ownerID, Building::Warehouse);

    // Farm completion
    if (completedFarms > farms)
    {
        constructionActive = false;

        turnEvents.push_back(
            "Farm construction completed!");
    }

    // Lumber mill completion
    if (completedLumberMills > lumberMills)
    {
        constructionActive = false;

        turnEvents.push_back(
            "Lumber mill construction completed!");
    }

    // Quarry completion
    if (completedQuarries > quarries)
    {
        constructionActive = false;

        turnEvents.push_back(
            "Quarry construction completed!");
    }

    // Warehouse completion
    if (completedWarehouses > warehouses)
    {
        constructionActive = false;

        turnEvents.push_back(
            "Warehouse construction completed!");
    }

    // Updated resource building statistics
    farms = completedFarms;
    lumberMills = completedLumberMills;
    quarries = completedQuarries;
    warehouses = completedWarehouses;
}

// Synchronize captured buildings
void ConstructionSystem::SynchronizeBuildings(
    const World& world,
    int ownerID)
{
    // Update housing statistics
    houses = world.CountBuildings(
        ownerID, Building::House);

    housingCapacity = 20 + houses * 10;

    // Update resource buildings
    farms = world.CountBuildings(
        ownerID, Building::Farm);

    lumberMills = world.CountBuildings(
        ownerID, Building::LumberMill);

    quarries = world.CountBuildings(
        ownerID, Building::Quarry);

    warehouses = world.CountBuildings(
        ownerID, Building::Warehouse);

    // Synchronize construction status
    constructionActive =
        world.HasActiveConstruction(ownerID, false);
}

// Manage autonomous construction
void ConstructionSystem::ManageConstruction(
    World& world, ResourceSystem& resources,
    int ownerID, int population,
    std::vector<std::string>& turnEvents)
{
    // Auto house construction
    const int houseWoodCost = 10;
    const int houseStoneCost = 5;

    if (population > 0 &&
        population * 100 >= housingCapacity * 80 &&
        !constructionActive)
    {
        if (resources.GetWood() >= houseWoodCost &&
            resources.GetStone() >= houseStoneCost)
        {
            if (world.StartHouseConstruction(ownerID))
            {
                resources.SpendWood(houseWoodCost);
                resources.SpendStone(houseStoneCost);

                constructionActive = true;

                turnEvents.push_back(
                    "House construction started!");
            }
            else
            {
                // Expand territory when housing requires more land
                if (world.ExpandTerritory(ownerID, true))
                {
                    turnEvents.push_back(
                        "Civilization expanded to find land for housing.");
                }
                else
                {
                    turnEvents.push_back(
                        "No available land for housing.");
                }
            }
        }
        else
        {
            turnEvents.push_back(
                "Insufficient resources to build housing.");
        }
    }

    // Resource building construction costs
    const int farmWoodCost = 15;
    const int farmStoneCost = 5;

    const int lumberMillWoodCost = 20;
    const int lumberMillStoneCost = 10;

    const int quarryWoodCost = 15;
    const int quarryStoneCost = 10;

    const int warehouseWoodCost = 25;
    const int warehouseStoneCost = 20;

    // Determine desired resource buildings
    int desiredFarms = (population + 19) / 20;
    int desiredLumberMills = population / 30;
    int desiredQuarries = population / 40;

    // Auto warehouse construction
    if (population > 0 &&
        !constructionActive &&
        (resources.GetFood() * 100 >=
            resources.GetFoodCapacity() * 80 ||
            resources.GetWood() * 100 >=
            resources.GetWoodCapacity() * 80 ||
            resources.GetStone() * 100 >=
            resources.GetStoneCapacity() * 80))
    {
        if (resources.GetWood() >= warehouseWoodCost &&
            resources.GetStone() >= warehouseStoneCost)
        {
            if (world.StartBuildingConstruction(
                ownerID, Building::Warehouse))
            {
                resources.SpendWood(warehouseWoodCost);
                resources.SpendStone(warehouseStoneCost);

                constructionActive = true;

                turnEvents.push_back(
                    "Warehouse construction started!");
            }
            else
            {
                if (world.ExpandTerritory(ownerID, true))
                {
                    turnEvents.push_back(
                        "Civilization expanded for resource buildings.");
                }
            }
        }
    }

    // Auto farm construction
    if (population > 0 &&
        farms < desiredFarms &&
        !constructionActive)
    {
        if (resources.GetWood() >= farmWoodCost &&
            resources.GetStone() >= farmStoneCost)
        {
            if (world.StartBuildingConstruction(
                ownerID, Building::Farm))
            {
                resources.SpendWood(farmWoodCost);
                resources.SpendStone(farmStoneCost);

                constructionActive = true;

                turnEvents.push_back(
                    "Farm construction started!");
            }
            else
            {
                if (world.ExpandTerritory(ownerID, true))
                {
                    turnEvents.push_back(
                        "Civilization expanded for resource buildings.");
                }
            }
        }
    }

    // Auto lumber mill construction
    if (population > 0 &&
        lumberMills < desiredLumberMills &&
        !constructionActive)
    {
        if (resources.GetWood() >= lumberMillWoodCost &&
            resources.GetStone() >= lumberMillStoneCost)
        {
            if (world.StartBuildingConstruction(
                ownerID, Building::LumberMill))
            {
                resources.SpendWood(lumberMillWoodCost);
                resources.SpendStone(lumberMillStoneCost);

                constructionActive = true;

                turnEvents.push_back(
                    "Lumber mill construction started!");
            }
            else
            {
                if (world.ExpandTerritory(ownerID, true))
                {
                    turnEvents.push_back(
                        "Civilization expanded for resource buildings.");
                }
            }
        }
    }

    // Auto quarry construction
    if (population > 0 &&
        quarries < desiredQuarries &&
        !constructionActive)
    {
        if (resources.GetWood() >= quarryWoodCost &&
            resources.GetStone() >= quarryStoneCost)
        {
            if (world.StartBuildingConstruction(
                ownerID, Building::Quarry))
            {
                resources.SpendWood(quarryWoodCost);
                resources.SpendStone(quarryStoneCost);

                constructionActive = true;

                turnEvents.push_back(
                    "Quarry construction started!");
            }
            else
            {
                if (world.ExpandTerritory(ownerID, true))
                {
                    turnEvents.push_back(
                        "Civilization expanded for resource buildings.");
                }
            }
        }
    }
}

// Housing access
int ConstructionSystem::GetHouses() const
{
    return houses;
}

int ConstructionSystem::GetHousingCapacity() const
{
    return housingCapacity;
}

bool ConstructionSystem::IsConstructionActive() const
{
    return constructionActive;
}

// Remove converted house
void ConstructionSystem::RemoveHouse()
{
    if (houses > 0)
    {
        houses--;

        housingCapacity = 20 + houses * 10;
    }
}

// Resource building access
int ConstructionSystem::GetFarms() const
{
    return farms;
}

int ConstructionSystem::GetLumberMills() const
{
    return lumberMills;
}

int ConstructionSystem::GetQuarries() const
{
    return quarries;
}

int ConstructionSystem::GetWarehouses() const
{
    return warehouses;
}