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

// Reset starting stats
void Civilization::Reset()
{
	population = 10;
	food = 50;
	wood = 20;
	stone = 10;

	// Initialize housing
	houses = 0;
	housingCapacity = 20;
	constructionActive = false;

	// Initialize resource buildings
	farms = 0;
	lumberMills = 0;
	quarries = 0;
	warehouses = 0;

	// Initialize resource storage capacity
	foodCapacity = 500;
	woodCapacity = 250;
	stoneCapacity = 250;

	// Initialize previous stats
	previousPopulation = population;
	previousFood = food;
	previousWood = wood;
	previousStone = stone;

	// Reset turn events
	turnEvents.clear();
}

// Update civilization each turn
void Civilization::Update(World& world)
{
	// Clear prior turn events
	turnEvents.clear();

	// Record previous turn stats
	previousPopulation = population;
	previousFood = food;
	previousWood = wood;
	previousStone = stone;

	// Stop development if population = 0
	if (population == 0)
	{
		std::cout << name << " has collapsed.\n";
		return;
	}

	// Count completed houses
	int completedHouses = world.CountBuildings(ownerID, Building::House);

	if (completedHouses > houses)
	{
		constructionActive = false;

		turnEvents.push_back("House construction completed!");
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

	// Calculate resource storage capacity
	foodCapacity = 500 + warehouses * 250;
	woodCapacity = 250 + warehouses * 150;
	stoneCapacity = 250 + warehouses * 150;

	// Count available terrain
	int grassland = world.CountTerrain(Terrain::Grassland);
	int forest = world.CountTerrain(Terrain::Forest);
	int water = world.CountTerrain(Terrain::Water);
	int mountain = world.CountTerrain(Terrain::Mountain);

	// Calculate terrain density
	int totalTiles = world.GetTotalTiles();

	if (totalTiles <= 0)
		return;

	double grasslandDensity = static_cast<double>(grassland) / totalTiles;
	double forestDensity = static_cast<double>(forest) / totalTiles;
	double waterDensity = static_cast<double>(water) / totalTiles;
	double mountainDensity = static_cast<double>(mountain) / totalTiles;

	/* TEST(terrain density)
	std::cout << "\nTotal tiles: " << totalTiles << '\n';
	std::cout << "Grassland: " << grasslandDensity * 100 << "%\n";
	std::cout << "Forest: " << forestDensity * 100 << "%\n";
	std::cout << "Water: " << waterDensity * 100 << "%\n";
	std::cout << "Mountain: " << mountainDensity * 100 << "%\n";
	*/

	// Resource production
	static std::random_device rd;
	static std::mt19937 generator(rd());
	std::uniform_int_distribution<int> harvest(50, 150);

	// Population-based gathering limits
	int foodLimit = population * 2;
	int woodLimit = population / 2;
	int stoneLimit = population / 3;

	// Density-based resource production
	int foodProduction = static_cast<int>(
		population * (grasslandDensity * 2.0 + waterDensity * 3.0));
	int woodProduction = static_cast<int>(
		population * forestDensity * 4.0);
	int stoneProduction = static_cast<int>(
		population * mountainDensity * 5.0);

	// Limit producion per population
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

	// Random resource porduction
	foodProduction = static_cast<int>(
		foodProduction * (harvest(generator) / 100.0));

	woodProduction = static_cast<int>(
		woodProduction * (harvest(generator) / 100.0));

	stoneProduction = static_cast<int>(
		stoneProduction * (harvest(generator) / 100.0));

	// Limit porduction per population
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
	foodProduction += farms * 10;
	woodProduction += lumberMills * 8;
	stoneProduction += quarries * 6;

	// Gathered resources
	food += foodProduction;
	wood += woodProduction;
	stone += stoneProduction;

	// Random world events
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
	food -= population;
	wood -= population / 5;
	//stone -= population / 5;

	if (wood < 0)
		wood = 0;

	if (stone < 0)
		stone = 0;

	// Population growth/decline
	if (food < 0)
	{
		int decline = population / 10 + 1;
		population -= decline;
		food = 0;

		turnEvents.push_back(
			"Food shortage! Population decreased by "
			+ std::to_string(decline) + ".");
	}
	else if (food >= population * 3 &&
		population < housingCapacity)
	{
		int growth = population / 20 + 1;

		if (population + growth > housingCapacity)
		{
			growth = housingCapacity - population;
		}

		population += growth;

		turnEvents.push_back(
			"Food surplus! Population increased by "
			+ std::to_string(growth) + ".");
	}
	else if (population >= housingCapacity)
	{
		turnEvents.push_back("Housing capacity reached. Population growth halted.");
	}
	else
	{
		turnEvents.push_back("Population remains stable.");
	}

	// Resource shortage events
	if (food == 0)
	{
		turnEvents.push_back("Food reserves are depleted.");
	}

	if (wood == 0)
	{
		turnEvents.push_back("Wood reserves are depleted.");
	}

	if (stone == 0)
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

	// Auto house construction
	const int houseWoodCost = 10;
	const int houseStoneCost = 5;

	if (population > 0 &&
		population * 100 >= housingCapacity * 80 &&
		!constructionActive)
	{
		if (wood >= houseWoodCost &&
			stone >= houseStoneCost)
		{
			if (world.StartHouseConstruction(ownerID))
			{
				wood -= houseWoodCost;
				stone -= houseStoneCost;

				constructionActive = true;

				turnEvents.push_back("House construction started!");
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
			turnEvents.push_back("Insufficient resourses to build housing.");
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
	int desiredFarms = population / 20;
	int desiredLumberMills = population / 30;
	int desiredQuarries = population / 40;

	// Auto warehouse construction
	if (population > 0 &&
		!constructionActive &&
		(food * 100 >= foodCapacity * 80 ||
			wood * 100 >= woodCapacity * 80 ||
			stone * 100 >= stoneCapacity * 80))
	{
		if (wood >= warehouseWoodCost &&
			stone >= warehouseStoneCost)
		{
			if (world.StartBuildingConstruction(
				ownerID, Building::Warehouse))
			{
				wood -= warehouseWoodCost;
				stone -= warehouseStoneCost;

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
		if (wood >= farmWoodCost &&
			stone >= farmStoneCost)
		{
			if (world.StartBuildingConstruction(
				ownerID, Building::Farm))
			{
				wood -= farmWoodCost;
				stone -= farmStoneCost;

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
		if (wood >= lumberMillWoodCost &&
			stone >= lumberMillStoneCost)
		{
			if (world.StartBuildingConstruction(
				ownerID, Building::LumberMill))
			{
				wood -= lumberMillWoodCost;
				stone -= lumberMillStoneCost;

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
		if (wood >= quarryWoodCost &&
			stone >= quarryStoneCost)
		{
			if (world.StartBuildingConstruction(
				ownerID, Building::Quarry))
			{
				wood -= quarryWoodCost;
				stone -= quarryStoneCost;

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

	// Limit stored resources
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

// Display civilization stats
void Civilization::Display() const
{
	// Calculate changes since last turn
	int populationChange = population - previousPopulation;
	int foodChange = food - previousFood;
	int woodChange = wood - previousWood;
	int stoneChange = stone - previousStone;

	std::cout << "\n--- " << name << " ---\n";
	
	std::cout << std::left << std::setw(15)
		<< "Population:" << population
		<< " (" << std::showpos << populationChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Food:" << food
		<< " (" << std::showpos << foodChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Wood:" << wood
		<< " (" << std::showpos << woodChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Stone:" << stone
		<< " (" << std::showpos << stoneChange
		<< std::noshowpos << ")\n";

	std::cout << std::left << std::setw(15)
		<< "Houses: " << houses << '\n';

	std::cout << std::left << std::setw(15)
		<< "Housing: " << population
		<< "/" << housingCapacity << '\n';

	std::cout << std::left << std::setw(15)
		<< "Farms:" << farms << '\n';

	std::cout << std::left << std::setw(15)
		<< "Lumber Mills:" << lumberMills << '\n';

	std::cout << std::left << std::setw(15)
		<< "Quarries:" << quarries << '\n';

	std::cout << std::left << std::setw(15)
		<< "Warehouses:" << warehouses << '\n';

	std::cout << "\n--- RESOURCE STORAGE ---\n";

	std::cout << std::left << std::setw(15)
		<< "Food" << food
		<< "/" << foodCapacity << '\n';

	std::cout << std::left << std::setw(15)
		<< "Wood:" << wood
		<< "/" << woodCapacity << '\n';

	std::cout << std::left << std::setw(15)
		<< "Stone:" << stone
		<< "/" << stoneCapacity << '\n';

	std::cout << std::left << std::setw(15)
		<< "Construction:"
		<< (constructionActive ? "Active" : "None")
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
		formatStat(population, housingCapacity, previousPopulation),
		formatStat(enemy.population, enemy.housingCapacity, enemy.previousPopulation));

	// Resources & storage
	displayRow("Food:",
		formatStat(food, foodCapacity, previousFood),
		formatStat(enemy.food, enemy.foodCapacity, enemy.previousFood));

	displayRow("Wood:",
		formatStat(wood, woodCapacity, previousWood),
		formatStat(enemy.wood, enemy.woodCapacity, enemy.previousWood));

	displayRow("Stone:",
		formatStat(stone, stoneCapacity, previousStone),
		formatStat(enemy.stone, enemy.stoneCapacity, enemy.previousStone));

	// Territory
	displayRow("Territory:",
		std::to_string(world.CountTerritory(ownerID)),
		std::to_string(world.CountTerritory(enemy.ownerID)));

	// Buildings
	displayRow("Houses:",
		std::to_string(houses),
		std::to_string(enemy.houses));

	displayRow("Farms:",
		std::to_string(farms),
		std::to_string(enemy.farms));

	displayRow("Lumber Mills:",
		std::to_string(lumberMills),
		std::to_string(enemy.lumberMills));

	displayRow("Quarries:",
		std::to_string(quarries),
		std::to_string(enemy.quarries));

	displayRow("Warehouses:",
		std::to_string(warehouses),
		std::to_string(enemy.warehouses));

	// Construction status
	displayRow("Construction:",
		constructionActive ? "Active" : "None",
		enemy.constructionActive ? "Active" : "None");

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
	food += amount;

	if (food < 0)
		food = 0;

	if (food > foodCapacity)
		food = foodCapacity;
}

// Modify wood
void Civilization::ModifyWood(int amount)
{
	wood += amount;

	if (wood < 0)
		wood = 0;

	if (wood > woodCapacity)
		wood = woodCapacity;
}

// Modify stone
void Civilization::ModifyStone(int amount)
{
	stone += amount;

	if (stone < 0)
		stone = 0;

	if (stone > stoneCapacity)
		stone = stoneCapacity;
}

// Add world event message
void Civilization::AddTurnEvent(const std::string& event)
{
	turnEvents.push_back(event);
}