#include "Civilization.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>


// Initialize civilization
Civilization::Civilization()
{
	Reset();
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
		std::cout << "Your civilization has collapsed.\n";
		return;
	}

	// Update building construction
	world.UpdateConstruction();

	// Count completed houses
	int completedHouses = world.CountBuildings(1, Building::House);

	if (completedHouses > houses)
	{
		constructionActive = false;

		turnEvents.push_back("House construction completed!");
	}

	houses = completedHouses;

	// Calculate housing capacity
	housingCapacity = 20 + houses * 10;

	// Count completed resource buildings
	int completedFarms = world.CountBuildings(1, Building::Farm);

	if (completedFarms > farms)
	{
		constructionActive = false;

		turnEvents.push_back("Farm construction completed!");
	}

	farms = completedFarms;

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

	// Random resource production
	foodProduction = foodProduction + harvest(generator) / 100;
	woodProduction = woodProduction + harvest(generator) / 100;
	stoneProduction = stoneProduction + harvest(generator) / 100;

	// Limit production per terrain
	if (foodProduction > foodTerrainLimit)
		foodProduction = foodTerrainLimit;

	if (woodProduction > woodTerrainLimit)
		woodProduction = woodTerrainLimit;

	if (stoneProduction > stoneTerrainLimit)
		stoneProduction = stoneTerrainLimit;

	// Gathered resources
	food += foodProduction;
	wood += woodProduction;
	stone += stoneProduction;

	// Resource building production bonuses
	foodProduction += farms * 10;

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
	int ownedTerritory = world.CountTerritory(1);

	if (population > 0 && ownedTerritory < territoryLimit)
	{
		if (world.ExpandTerritory(1))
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
			if (world.StartHouseConstruction(1))
			{
				wood -= houseWoodCost;
				stone -= houseStoneCost;

				constructionActive = true;

				turnEvents.push_back("House construction started!");
			}
			else
			{
				// Expand territory when housing requires more land
				if (world.ExpandTerritory(1, true))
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

	// Auto farm construction
	const int farmWoodCost = 15;
	const int farmStoneCost = 5;
	int desiredFarms = population / 20;

	if (population > 0 &&
		farms < desiredFarms &&
		!constructionActive)
	{
		if (wood >= farmWoodCost &&
			stone >= farmStoneCost)
		{
			if (world.StartBuildingConstruction(1, Building::Farm))
			{
				wood -= farmWoodCost;
				stone -= farmStoneCost;

				constructionActive = true;

				turnEvents.push_back("Farm construction started!");
			}
		}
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

	std::cout << "\n--- CIVILIZATION ---\n";
	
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
		<< "Construction:"
		<< (constructionActive ? "Active" : "None")
		<< '\n';

	std::cout << std::right;
}

// Display turn events
void Civilization::DisplayEvents() const
{
	std::cout << "\n--- TURN EVENTS ---\n";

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