#include "ConstructionSystem.h"
#include "Military.h"
#include "PopulationSystem.h"
#include "ResourceSystem.h"
#include "World.h"

// Initialize military ssytem
Military::Military()
{
	Reset();
}

// Reset military statistics
void Military::Reset()
{
	units = 0;
	barracks = 0;
	constructionActive = false;
}

// Validate military construction requirements
bool Military::CanConstruct(
	int wood, int stone,
	int population, int houses) const
{
	return !constructionActive &&
		wood >= woodCost &&
		stone >= stoneCost &&
		population > populationCost &&
		houses >= 1;
}

// Build military barracks
bool Military::BuildBarracks(
	World& world,
	ResourceSystem& resources,
	ConstructionSystem& construction,
	int ownerID, PopulationSystem& populationSystem,
	std::vector<std::string>& turnEvents)
{
	// Validate construction requirements
	if (!CanConstruct(
		resources.GetWood(),
		resources.GetStone(),
		populationSystem.GetPopulation(),
		construction.GetHouses()))
	{
		return false;
	}

	// Find available house
	if (!world.StartBarracksConstruction(ownerID))
	{
		return false;
	}

	// Deduct construction costs
	resources.SpendWood(woodCost);
	resources.SpendStone(stoneCost);

	// Convert civilian population
	populationSystem.ModifyPopulation(-populationCost);

	// Update housing stats
	construction.RemoveHouse();

	// Begin military construction
	StartConstruction();

	turnEvents.push_back(
		"Barracks construction started!");

	return true;
}

// Manage auto military construction
void Military::ManageConstruction(
	World& world,
	ResourceSystem& resources,
	ConstructionSystem& construction,
	int ownerID, PopulationSystem& populationSystem,
	std::vector<std::string>& turnEvents)
{
	// Auto military requirements
	const int minimumPopulation = 25;
	const int minimumMilitary = 5;

	int population = populationSystem.GetPopulation();

	// Protect civilian population
	if (population < minimumPopulation)
		return;

	// Determine desired military size
	int desiredMilitary = population / 4;

	if (desiredMilitary < minimumMilitary)
		desiredMilitary = minimumMilitary;

	// Check military requirements
	if (units >= desiredMilitary)
		return;

	// Construct military barracks
	BuildBarracks(
		world, resources, construction,
		ownerID, populationSystem, turnEvents);
}

// Start military construction
void Military::StartConstruction()
{
	constructionActive = true;
}

// Complete military construction
void Military::CompleteConstruction()
{
	if (!constructionActive)
		return;

	barracks++;
	units += recruitmentAmount;

	constructionActive = false;
}

// Update military construction
void Military::UpdateConstruction(
	const World& world, int ownerID,
	std::vector<std::string>& turnEvents)
{
	if (!constructionActive)
		return;

	int completedBarracks =
		world.CountBuildings(ownerID, Building::Barracks);

	if (completedBarracks > barracks)
	{
		CompleteConstruction();

		turnEvents.push_back(
			"Barracks completed! 5 military units recruited.");
	}
}

// Synchronize captured barracks
void Military::SynchronizeBarracks(
	const World& world,
	int ownerID)
{
	// Update completed barracks
	barracks = world.CountBuildings(
		ownerID, Building::Barracks);

	// Synchronize construction status
	constructionActive =
		world.HasActiveConstruction(ownerID, true);
}

// Remove military units
void Military::RemoveUnits(int amount)
{
	if (amount <= 0)
		return;

	units -= amount;

	if (units < 0)
		units = 0;
}

// Military access
int Military::GetUnits() const
{
	return units;
}

int Military::GetBarracks() const
{
	return barracks;
}

bool Military::IsConstructionActive() const
{
	return constructionActive;
}

// Constrtuction cost access
int Military::GetWoodCost() const
{
	return woodCost;
}

int Military::GetStoneCost() const
{
	return stoneCost;
}

int Military::GetPopulationCost() const
{
	return populationCost;
}