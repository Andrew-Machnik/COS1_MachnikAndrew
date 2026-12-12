#include "Civilization.h"
#include "WorldEvent.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>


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
	return population;
}

// Reset starting stats
void Civilization::Reset()
{
	population = 10;

	// Reset resource system
	resources.Reset();

	// Reset construction system
	construction.Reset();

	// Reset military system
	military.Reset();

	// Initialize previous stats
	previousPopulation = population;

	// Reset turn events
	turnEvents.clear();
}

// Record previous turn statistics
void Civilization::RecordTurnStatistics()
{
	previousPopulation = population;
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
	if (population == 0)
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
		world, population,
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
	if (population <= 0)
	{
		turnEvents.push_back(name + " has collapsed.");
		return;
	}

	// Resource consumption
	resources.ConsumeResources(population);

	// Population growth/decline
	if (resources.GetFood() < 0)
	{
		int decline = population / 10 + 1;
		population -= decline;

		resources.ModifyFood(-resources.GetFood());

		turnEvents.push_back(
			"Food shortage! Population decreased by "
			+ std::to_string(decline) + ".");
	}
	else if (resources.GetFood() >= population * 3 &&
		population < construction.GetHousingCapacity())
	{
		int growth = population / 20 + 1;

		if (population + growth > construction.GetHousingCapacity())
		{
			growth = construction.GetHousingCapacity() - population;
		}

		population += growth;

		turnEvents.push_back(
			"Food surplus! Population increased by "
			+ std::to_string(growth) + ".");
	}
	else if (population >= construction.GetHousingCapacity())
	{
		turnEvents.push_back(
			"Housing capacity reached. Population growth halted.");
	}
	else
	{
		turnEvents.push_back("Population remains stable.");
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
	int territoryLimit = 3 + population / 10;
	int ownedTerritory = world.CountTerritory(ownerID);

	if (population > 0 && ownedTerritory < territoryLimit)
	{
		if (world.ExpandTerritory(ownerID))
		{
			turnEvents.push_back("Civilization claimed new territory!");
		}
	}

	// Manage autonomous construction
	construction.ManageConstruction(
		world, resources, ownerID,
		population, turnEvents);

	// Limit stored resources
	resources.LimitResources(turnEvents);
}

// Display civilization stats
void Civilization::Display() const
{
	// Calculate changes since last turn
	int populationChange = population - previousPopulation;

	int foodChange =
		resources.GetFood() - resources.GetPreviousFood();

	int woodChange =
		resources.GetWood() - resources.GetPreviousWood();

	int stoneChange =
		resources.GetStone() - resources.GetPreviousStone();

	std::cout << "\n--- " << name << " ---\n";

	std::cout << std::left << std::setw(15)
		<< "Population:" << population
		<< " (" << std::showpos << populationChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Food:" << resources.GetFood()
		<< " (" << std::showpos << foodChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Wood:" << resources.GetWood()
		<< " (" << std::showpos << woodChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Stone:" << resources.GetStone()
		<< " (" << std::showpos << stoneChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Houses: " << construction.GetHouses() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Housing: " << population
		<< "/" << construction.GetHousingCapacity() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Farms:" << construction.GetFarms() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Lumber Mills:" << construction.GetLumberMills() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Quarries:" << construction.GetQuarries() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Warehouses:" << construction.GetWarehouses() << '\n';

	std::cout << "\n--- RESOURCE STORAGE ---\n";

	std::cout << std::left << std::setw(15)
		<< "Food" << resources.GetFood()
		<< "/" << resources.GetFoodCapacity() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Wood:" << resources.GetWood()
		<< "/" << resources.GetWoodCapacity() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Stone:" << resources.GetStone()
		<< "/" << resources.GetStoneCapacity() << '\n';

	std::cout << std::left << std::setw(15)
		<< "Construction:"
		<< (construction.IsConstructionActive() ? "Active" : "None")
		<< '\n';

	std::cout << std::right;
}

// Display civilization comparison
void Civilization::DisplayComparison(
	const Civilization& enemy,
	const World& world) const
{
	// Format statistics | capacity | turn change
	auto formatStat = [](int amount, int capacity, int previous)
		{
			std::ostringstream output;

			output << amount << "/" << capacity
				<< " (" << std::showpos << amount - previous << ")";

			return output.str();
		};

	// Display comparison rows
	auto displayRow = [](const std::string& label,
		const std::string& playerValue,
		const std::string& enemyValue)
		{
			std::cout << std::left << std::setw(17) << label
				<< std::setw(24) << playerValue << enemyValue << '\n';
		};

	// Civilization headings
	std::cout << "\n";

	displayRow("STATISTICS", name, enemy.name);

	std::cout << std::string(65, '-') << '\n';

	// Population & housing
	displayRow("Population:",
		formatStat(
			population,
			construction.GetHousingCapacity(),
			previousPopulation),
		formatStat(
			enemy.population,
			enemy.construction.GetHousingCapacity(),
			enemy.previousPopulation));

	// Military statistics
	displayRow("Military Units:",
		std::to_string(military.GetUnits()),
		std::to_string(enemy.military.GetUnits()));

	// Resources & storage
	displayRow("Food:",
		formatStat(
			resources.GetFood(),
			resources.GetFoodCapacity(),
			resources.GetPreviousFood()),
		formatStat(
			enemy.resources.GetFood(),
			enemy.resources.GetFoodCapacity(),
			enemy.resources.GetPreviousFood()));

	displayRow("Wood:",
		formatStat(
			resources.GetWood(),
			resources.GetWoodCapacity(),
			resources.GetPreviousWood()),
		formatStat(
			enemy.resources.GetWood(),
			enemy.resources.GetWoodCapacity(),
			enemy.resources.GetPreviousWood()));

	displayRow("Stone:",
		formatStat(
			resources.GetStone(),
			resources.GetStoneCapacity(),
			resources.GetPreviousStone()),
		formatStat(
			enemy.resources.GetStone(),
			enemy.resources.GetStoneCapacity(),
			enemy.resources.GetPreviousStone()));

			// Territory
			displayRow("Territory:",
				std::to_string(world.CountTerritory(ownerID)),
				std::to_string(world.CountTerritory(enemy.ownerID)));

			// Buildings
			displayRow("Houses:",
				std::to_string(construction.GetHouses()),
				std::to_string(enemy.construction.GetHouses()));

			displayRow("Farms:",
				std::to_string(construction.GetFarms()),
				std::to_string(enemy.construction.GetFarms()));

			displayRow("Lumber Mills:",
				std::to_string(construction.GetLumberMills()),
				std::to_string(enemy.construction.GetLumberMills()));

			displayRow("Quarries:",
				std::to_string(construction.GetQuarries()),
				std::to_string(enemy.construction.GetQuarries()));

			displayRow("Warehouses:",
				std::to_string(construction.GetWarehouses()),
				std::to_string(enemy.construction.GetWarehouses()));

			displayRow("Barracks:",
				std::to_string(military.GetBarracks()),
				std::to_string(enemy.military.GetBarracks()));

			// Construction status
			displayRow("Construction:",
				construction.IsConstructionActive() ? "Active" : "None",
				enemy.construction.IsConstructionActive() ? "Active" : "None");

			displayRow("Military Build:",
				military.IsConstructionActive() ? "Active" : "None",
				enemy.military.IsConstructionActive() ? "Active" : "None");

			std::cout << std::right;
}

// Display turn events
void Civilization::DisplayEvents() const
{
	std::cout << "\n---" << name << " TURN EVENTS ---\n";

	if (turnEvents.empty())
	{
		std::cout << "No events this turn.\n";
		return;
	}

	for (const std::string& event : turnEvents)
	{
		std::cout << "- " << event << '\n';
	}
}

// Display compact turn events
void Civilization::DisplayCompactEvents() const
{
	std::cout << name << ":\n";

	if (turnEvents.empty())
	{
		std::cout << " No events.\n";
		return;
	}

	// Limit displayed events
	int displayedEvents = 0;
	const int maximumEvents = 2;

	for (const std::string& event : turnEvents)
	{
		if (displayedEvents >= maximumEvents)
			break;

		std::cout << " - " << event << '\n';

		displayedEvents++;
	}

	// Display remaining event count
	if (turnEvents.size() > maximumEvents)
	{
		std::cout << " + "
			<< turnEvents.size() - maximumEvents
			<< " more event(s).\n";
	}
}

// Validate military construction
bool Civilization::CanBuildBarracks() const
{
	return military.CanConstruct(
		resources.GetWood(),
		resources.GetStone(),
		population,
		construction.GetHouses());
}

// Build military barracks
bool Civilization::BuildBarracks(World& world)
{
	return military.BuildBarracks(
		world, resources, construction,
		ownerID, population, turnEvents);
}

// Manage auto military
void Civilization::ManageMilitary(World& world)
{
	military.ManageConstruction(
		world, resources, construction,
		ownerID, population, turnEvents);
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
	population += amount;

	if (population < 0)
		population = 0;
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