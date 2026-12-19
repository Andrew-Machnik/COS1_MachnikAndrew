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
    requestedBuilding = Building::None;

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

    // Verify whether a civilian project is still active
    constructionActive =
        world.HasActiveConstruction(ownerID, false);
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

// Store the player's next construction priority
void ConstructionSystem::RequestConstruction(Building building)
{
    requestedBuilding = building;
}

// Start a civilian project using its standard construction costs
bool ConstructionSystem::StartProject(
    World& world, ResourceSystem& resources,
    int ownerID, Building building,
    std::vector<std::string>& turnEvents)
{
    int woodCost = 0;
    int stoneCost = 0;
    std::string buildingName;

    switch (building)
    {
    case Building::House:
        woodCost = 10;
        stoneCost = 5;
        buildingName = "House";
        break;

    case Building::Farm:
        woodCost = 15;
        stoneCost = 5;
        buildingName = "Farm";
        break;

    case Building::LumberMill:
        woodCost = 20;
        stoneCost = 10;
        buildingName = "Lumber mill";
        break;

    case Building::Quarry:
        woodCost = 15;
        stoneCost = 10;
        buildingName = "Quarry";
        break;

    case Building::Warehouse:
        woodCost = 25;
        stoneCost = 20;
        buildingName = "Warehouse";
        break;

    default:
        return false;
    }

    // Wait for enough resources before attempting construction
    if (resources.GetWood() < woodCost ||
        resources.GetStone() < stoneCost)
    {
        turnEvents.push_back(
            "Waiting for resources: " + buildingName + ".");
        return false;
    }

    // Expand once if additional construction land is needed
    if (!world.StartBuildingConstruction(ownerID, building))
    {
        if (world.ExpandTerritory(ownerID, true))
        {
            turnEvents.push_back(
                "Expanded territory for " + buildingName + ".");
        }
        else
        {
            turnEvents.push_back(
                "No available land for " + buildingName + ".");
        }

        return false;
    }

    // Deduct costs only when construction successfully starts
    resources.SpendWood(woodCost);
    resources.SpendStone(stoneCost);

    constructionActive = true;
    turnEvents.push_back(
        buildingName + " construction started.");

    return true;
}

// Manage autonomous construction
void ConstructionSystem::ManageConstruction(
    World& world, ResourceSystem& resources,
    int ownerID, int population, int militaryUnits,
    std::vector<std::string>& turnEvents)
{
    // Only one civilian project can run at a time
    if (population <= 0)
        return;

    if (constructionActive)
    {
        if (requestedBuilding != Building::None)
        {
            turnEvents.push_back(
                "Player request waiting for current project.");
        }

        return;
    }

    // Player intervention takes priority over automatic construction
    if (requestedBuilding != Building::None)
    {
        if (StartProject(world, resources, ownerID,
            requestedBuilding, turnEvents))
        {
            requestedBuilding = Building::None;

            turnEvents.push_back(
                "Player construction request started.");
        }

        return;
    }

    // Calculate desired resource buildings
    int totalPopulation = population + militaryUnits;

    int desiredFarms = (totalPopulation + 19) / 20;
    int desiredLumberMills = (population + 29) / 30;
    int desiredQuarries = (population + 39) / 40;

    // Build extra food production if reserves are low
    bool lowFood = resources.GetFood() < totalPopulation * 2;

    bool needsHousing =
        population * 100 >= housingCapacity * 80;

    // Storage is the last priority and limited by population
    int desiredWarehouses = 1 + population / 40;

    bool needsStorage =
        resources.GetFood() * 100 >=
        resources.GetFoodCapacity() * 90 ||

        resources.GetWood() * 100 >=
        resources.GetWoodCapacity() * 90 ||

        resources.GetStone() * 100 >=
        resources.GetStoneCapacity() * 90;

    Building nextBuilding = Building::None;

    // Select the single highest-priority building
    if (lowFood && farms < desiredFarms + 1)
        nextBuilding = Building::Farm;

    else if (needsHousing)
        nextBuilding = Building::House;

    else if (farms < desiredFarms)
        nextBuilding = Building::Farm;

    else if (lumberMills < desiredLumberMills)
        nextBuilding = Building::LumberMill;

    else if (quarries < desiredQuarries)
        nextBuilding = Building::Quarry;

    else if (needsStorage && warehouses < desiredWarehouses)
        nextBuilding = Building::Warehouse;

    // Start or prepare land for the selected project
    if (nextBuilding != Building::None)
    {
        StartProject(world, resources, ownerID,
            nextBuilding, turnEvents);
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