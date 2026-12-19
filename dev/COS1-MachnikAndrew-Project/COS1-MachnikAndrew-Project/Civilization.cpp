#include "Civilization.h"
#include "CivilizationDisplay.h"
#include "WorldEvent.h"
#include <cstdlib>
#include <iostream>
#include <memory>
#include <random>


// Initialize civilization
Civilization::Civilization(
	int id, const std::string& civilizationName)
	: ownerID(id), name(civilizationName)
{
	Reset();
}

// Get civilization identity
int Civilization::GetOwnerID() const
{
	return ownerID;
}

const std::string& Civilization::GetName() const
{
	return name;
}

// Get civilian population
int Civilization::GetPopulation() const
{
	return populationSystem.GetPopulation();
}

// Reset starting stats
void Civilization::Reset()
{
	// Reset population system
	populationSystem.Reset();

	// Reset resource system
	resources.Reset();

	// Reset construction system
	construction.Reset();

	// Reset military system
	military.Reset();

	// Reset turn events
	turnEvents.clear();
}

// Record previous turn statistics
void Civilization::RecordTurnStatistics()
{
	populationSystem.RecordTurnStatistics();
	resources.RecordTurnStatistics();
}

// Update civilization each turn
void Civilization::Update(World& world)
{
	// Clear prior turn events
	turnEvents.clear();

	// Record previous turn stats
	RecordTurnStatistics();

	// Stop development if population = 0
	if (GetPopulation() == 0)
	{
		std::cout << name << " has collapsed.\n";
		return;
	}

	// Update building statistics
	construction.UpdateBuildingStatistics(
		world, ownerID, turnEvents);

	// Update military construction
	military.UpdateConstruction(
		world, ownerID, turnEvents);

	// Calculate resource storage capacity
	resources.UpdateCapacity(
		construction.GetWarehouses());

	// Gather resources
	resources.GatherResources(
		world, GetPopulation(),
		construction.GetFarms(),
		construction.GetLumberMills(),
		construction.GetQuarries());

	// Random world events
	static std::random_device rd;
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<int> eventChance(1, 100);
	std::uniform_int_distribution<int> eventType(1, 3);

	if (eventChance(generator) <= 15)
	{
		std::unique_ptr<WorldEvent> worldEvent;

		switch (eventType(generator))
		{
		case 1:
			worldEvent = std::make_unique<Drought>();
			break;

		case 2:
			worldEvent = std::make_unique<Wildfire>();
			break;

		case 3:
			worldEvent = std::make_unique<Earthquake>();
			break;
		}

		if (worldEvent)
		{
			AddTurnEvent("World Event: " + worldEvent->GetName());
			worldEvent->Apply(*this);
		}
	}

	// Check civilization survival
	if (GetPopulation() <= 0)
	{
		turnEvents.push_back(name + " has collapsed.");
		return;
	}

	// Resource consumption
	resources.ConsumeResources(
		GetPopulation(),
		GetMilitaryUnits());

	// Population growth/decline
	populationSystem.UpdatePopulation(
		resources,
		construction.GetHousingCapacity(),
		turnEvents);

	// Check survival after starvation
	if (GetPopulation() <= 0)
	{
		turnEvents.push_back(
			name + " has collapsed.");

		resources.LimitResources(turnEvents);

		return;
	}

	// Resource shortage events
	if (resources.GetFood() == 0)
	{
		turnEvents.push_back("Food reserves are depleted.");
	}

	if (resources.GetWood() == 0)
	{
		turnEvents.push_back("Wood reserves are depleted.");
	}

	if (resources.GetStone() == 0)
	{
		turnEvents.push_back("Stone reserves are depleted.");
	}

	// Auto territorial expansion
	int territoryLimit = 3 + GetPopulation() / 10;
	int ownedTerritory = world.CountTerritory(ownerID);

	if (GetPopulation() > 0 && ownedTerritory < territoryLimit)
	{
		if (world.ExpandTerritory(ownerID))
		{
			turnEvents.push_back("Civilization claimed new territory!");
		}
	}

	// Manage autonomous construction
	construction.ManageConstruction(
		world, resources, ownerID,
		GetPopulation(), GetMilitaryUnits(), turnEvents);

	// Limit stored resources
	resources.LimitResources(turnEvents);
}

// Forward the player construction request
void Civilization::RequestConstruction(Building building)
{
	construction.RequestConstruction(building);
}

// Display civilization stats
void Civilization::Display() const
{
	CivilizationDisplay::Display(*this);
}

// Display civilization comparison
void Civilization::DisplayComparison(
	const Civilization& enemy,
	const World& world) const
{
	CivilizationDisplay::DisplayComparison(
		*this, enemy, world);
}

// Display turn events
void Civilization::DisplayEvents() const
{
	CivilizationDisplay::DisplayEvents(*this);
}

// Display compact turn events
void Civilization::DisplayCompactEvents() const
{
	CivilizationDisplay::DisplayCompactEvents(*this);
}

// Validate military construction
bool Civilization::CanBuildBarracks() const
{
	return military.CanConstruct(
		resources.GetWood(),
		resources.GetStone(),
		GetPopulation(),
		construction.GetHouses());
}

// Build military barracks
bool Civilization::BuildBarracks(World& world)
{
	return military.BuildBarracks(
		world, resources, construction,
		ownerID, populationSystem, turnEvents);
}

// Manage auto military
void Civilization::ManageMilitary(World& world)
{
	military.ManageConstruction(
		world, resources, construction,
		ownerID, populationSystem, turnEvents);
}

// Military combat access
int Civilization::GetMilitaryUnits() const
{
	return military.GetUnits();
}

int Civilization::GetBarracks() const
{
	return military.GetBarracks();
}

// Remove military casualties
void Civilization::RemoveMilitaryUnits(int amount)
{
	military.RemoveUnits(amount);
}

// Synchronize captured territory
void Civilization::SynchronizeTerritory(
	const World& world)
{
	// Update captured buildings
	construction.SynchronizeBuildings(
		world, ownerID);

	// Update captured barracks
	military.SynchronizeBarracks(
		world, ownerID);

	// Update resource storage capacity
	resources.UpdateCapacity(
		construction.GetWarehouses());

	// Limit stored resources
	resources.LimitResources(turnEvents);
}

// Modify Population
void Civilization::ModifyPopulation(int amount)
{
	populationSystem.ModifyPopulation(amount);
}

// Modify food
void Civilization::ModifyFood(int amount)
{
	resources.ModifyFood(amount);
}

// Modify wood
void Civilization::ModifyWood(int amount)
{
	resources.ModifyWood(amount);
}

// Modify stone
void Civilization::ModifyStone(int amount)
{
	resources.ModifyStone(amount);
}

// Add world event message
void Civilization::AddTurnEvent(const std::string& event)
{
	turnEvents.push_back(event);
}