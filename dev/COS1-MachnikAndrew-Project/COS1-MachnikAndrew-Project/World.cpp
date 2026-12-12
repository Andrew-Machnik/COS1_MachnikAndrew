#include "World.h"
#include <iostream>
#include <random>

// Initialize world dimentions
World::World(int worldWidth, int worldHeight)
{
	width = worldWidth;
	height = worldHeight;

	tiles.resize(width * height);
}

// Display world grid
void World::Display() const
{
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;

			// Display terrain & buildings
			int ownerID = tiles[index].GetOwnerID();

			if (tiles[index].GetActivity() != TileActivity::None ||
				(tiles[index].GetBuilding() != Building::None &&
					tiles[index].GetBuilding() != Building::Settlement))
			{
				// Civilization building symbol colors
				if (ownerID == 1)
					std::cout << "\033[38;2;40;100;255m";
				else if (ownerID == 2)
					std::cout << "\033[38;2;255;40;40m";

				std::cout << tiles[index].GetColor()
					<< tiles[index].GetSymbol()
					<< "\033[0m";
			}
			else if (tiles[index].GetBuilding() == Building::Settlement)
			{
				// Civilization settlement colors
				if (ownerID == 1)
					std::cout << "\033[48;2;30;60;160m";
				else if (ownerID == 2)
					std::cout << "\033[48;2;160;30;30m";

				std::cout << "S "
					<< "\033[0m";
			}
			else if (ownerID != 0)
			{
				// Civilization territory colors
				if (ownerID == 1)
					std::cout << "\033[48;2;70;130;230m";
				else if (ownerID == 2)
					std::cout << "\033[48;2;220;70;70m";

				std::cout << "  "
					<< "\033[0m";
			}
			else
			{
				std::cout << tiles[index].GetColor()
					<< (tiles[index].GetTerrain() == Terrain::Grassland
						? "  " : tiles[index].GetSymbol())
					<< "\033[0m";
			}
		}

		std::cout << '\n';
	}
}

// Generate connected terrain regions
void World::Generate()
{
	std::random_device rd;
	std::mt19937 generator(rd());

	// Random region positions
	std::uniform_int_distribution<int> randomX(0, width - 1);
	std::uniform_int_distribution<int> randomY(0, height - 1);
	std::uniform_int_distribution<int> radius(2, 3);
	std::uniform_real_distribution<double> boundaryVariation(0.75, 1.25);

	// Initialize world tiles
	for (Tile& tile : tiles)
	{
		tile.SetTerrain(Terrain::Grassland);
		tile.SetBuilding(Building::None);
		tile.SetOwnerID(0);
		tile.SetActivity(TileActivity::None);
		tile.SetTurnsRemaining(0);
	}

	// Determin number of regions
	int regionCount = width * height / 40 + 1;
	if (regionCount < 3)
	{
		regionCount = 3;
	}

	std::discrete_distribution<int> terrainType(
		{ 60, 20, 20 }
	);

	// Generate terrain regions
	for (int i = 0; i < regionCount; i++)
	{
		int centerX = randomX(generator);
		int centerY = randomY(generator);
		int radiusX = radius(generator);
		int radiusY = radius(generator);

		Terrain terrain;

		switch (i < 3 ? i : terrainType(generator))
		{
		case 0:
			terrain = Terrain::Forest;
			break;

		case 1:
			terrain = Terrain::Water;
			break;

		case 2:
			terrain = Terrain::Mountain;
			break;
		}

		// Fill surrounding area
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				// Calculate distance from region center
				double dx = static_cast<double>(x - centerX);
				double dy = static_cast<double>(y - centerY);

				// Calculate elliptical area
				double distance =
					(dx * dx) / (radiusX * radiusX) +
					(dy * dy) / (radiusY * radiusY);

				// Random terrain boundaries
				if (distance <= boundaryVariation(generator))
				{
					int index = y * width + x;

					// Preserve existing terrain regions
					if (tiles[index].GetTerrain() == Terrain::Grassland)
					{
						tiles[index].SetTerrain(terrain);
					}
				}
			}
		}
	}

	// Minimum terrain coverage
	int totalTiles = GetTotalTiles();

	Terrain requiredTerrain[] =
	{
		Terrain::Grassland,
		Terrain::Forest,
		Terrain::Water,
		Terrain::Mountain
	};

	int minimumTiles[] =
	{
		(totalTiles * 45 + 99) / 100,
		(totalTiles * 15 + 99) / 100,
		(totalTiles * 5 + 99) / 100,
		(totalTiles * 5 + 99) / 100
	};

	// Balance terrain coverage
	for (int i = 0; i < 4; i++)
	{
		while (CountTerrain(requiredTerrain[i]) < minimumTiles[i])
		{
			int index = randomY(generator) * width
				+ randomX(generator);

			Terrain currentTerrain = tiles[index].GetTerrain();

			for (int j = 0; j < 4; j++)
			{
				if (currentTerrain == requiredTerrain[j] &&
					CountTerrain(currentTerrain) > minimumTiles[j])
				{
					tiles[index].SetTerrain(requiredTerrain[i]);
					break;
				}
			}
		}
	}
	
}

// Count terrain tiles
int World::CountTerrain(Terrain terrain) const
{
	int count = 0;

	for (const Tile& tile : tiles)
	{
		if (tile.GetTerrain() == terrain)
		{
			count++;
		}
	}

	return count;
}

// Calculate total world tiles
int World::GetTotalTiles() const
{
	return width * height;
}

// Resize world
void World::Resize(int worldWidth, int worldHeight)
{
	width = worldWidth;
	height = worldHeight;

	tiles.clear();
	tiles.resize(width * height);
}

// Place civilization settlement
bool World::PlaceSettlement(int ownerID)
{
	std::vector<int> validTiles;

	// Find available grassland tiles
	for (int i = 0; i < GetTotalTiles(); i++)
	{
		if (tiles[i].GetTerrain() == Terrain::Grassland &&
			tiles[i].GetBuilding() == Building::None &&
			tiles[i].GetOwnerID() == 0)
		{
			validTiles.push_back(i);
		}
	}

	// Check available locaations
	if (validTiles.empty())
	{
		return false;
	}

	// Select random settlement locations
	std::random_device rd;
	std::mt19937 generator(rd());

	std::uniform_int_distribution<int> location(
		0, static_cast<int>(validTiles.size()) - 1
	);

	int index = validTiles[location(generator)];

	// Establish settlement
	tiles[index].SetBuilding(Building::Settlement);
	tiles[index].SetOwnerID(ownerID);

	return true;
}

// Count ownered territory
int World::CountTerritory(int ownerID) const
{
	int count = 0;

	for (const Tile& tile : tiles)
	{
		if (tile.GetOwnerID() == ownerID)
		{
			count++;
		}
	}

	return count;
}

// Expand civilization territory
bool World::ExpandTerritory(int ownerID, bool prioritizeGrassland)
{
	std::vector<int> bestTiles;
	int bestScore = -1;

	// Find available neighbor tiles
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;

			Tile* candidate = &tiles[index];

			if (candidate->GetOwnerID() != 0 ||
				candidate->GetTerrain() == Terrain::Water ||
				candidate->GetBuilding() != Building::None)
			{
				continue;
			}

			// Count neighboring territory
			int ownedNeighbors = 0;

			if (x > 0 &&
				tiles[index - 1].GetOwnerID() == ownerID)
				ownedNeighbors++;

			if (x < width - 1 &&
				tiles[index + 1].GetOwnerID() == ownerID)
				ownedNeighbors++;

			if (y > 0 &&
				tiles[index - width].GetOwnerID() == ownerID)
				ownedNeighbors++;

			if (y < height - 1 &&
				tiles[index + width].GetOwnerID() == ownerID)
				ownedNeighbors++;

			if (ownedNeighbors == 0)
				continue;

			// Score territory
			int score = ownedNeighbors * 10;

			switch (candidate->GetTerrain())
			{
			case Terrain::Grassland:
				score += 5;
				break;

			case Terrain::Forest:
				score += 4;
				break;

			case Terrain::Mountain:
				score += 3;
				break;

			default:
				break;
			}

			// Prioritize construction land
			if (prioritizeGrassland &&
				candidate->GetTerrain() == Terrain::Grassland)
			{
				score += 100;
			}

			// Score highest scoring tiles
			if (score > bestScore)
			{
				bestScore = score;
				bestTiles.clear();
				bestTiles.push_back(index);
			}
			else if (score == bestScore)
			{
				bestTiles.push_back(index);
			}
		}
	}

	// Check expansion opportunities
	if (bestTiles.empty())
		return false;

	// Select Territory
	static std::random_device rd;
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<int> location(
		0, static_cast<int>(bestTiles.size()) - 1
	);

	Tile* selectedTile = &tiles[bestTiles[location(generator)]];

	// Claim territory
	selectedTile->SetOwnerID(ownerID);

	return true;
}

// Detect shared civilization borders
bool World::HasSharedBorder(
	int firstOwnerID,
	int secondOwnerID) const
{
	// Validate civilization ownership
	if (firstOwnerID <= 0 ||
		secondOwnerID <= 0 ||
		firstOwnerID == secondOwnerID)
	{
		return false;
	}

	// Search civilization territory
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;

			if (tiles[index].GetOwnerID() != firstOwnerID)
				continue;

			// Check left
			if (x > 0 &&
				tiles[index - 1].GetOwnerID() ==
				secondOwnerID)
			{
				return true;
			}

			// Check right
			if (x < width - 1 &&
				tiles[index + 1].GetOwnerID() ==
				secondOwnerID)
			{
				return true;
			}

			// Check upper
			if (y > 0 &&
				tiles[index - width].GetOwnerID() ==
				secondOwnerID)
			{
				return true;
			}

			// Check lower
			if (y < height - 1 &&
				tiles[index + width].GetOwnerID() ==
				secondOwnerID)
			{
				return true;
			}
		}
	}

	return false;
}

// Capture enemy territory
bool World::CaptureTerritory(
	int attackerID,
	int defenderID)
{
	// Validate civilization ownership
	if (attackerID <= 0 ||
		defenderID <= 0 ||
		attackerID == defenderID)
	{
		return false;
	}

	std::vector<int> availableTiles;

	// Find bordering enemy territory
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;
			Tile& tile = tiles[index];

			// Validate enemy territory
			if (tile.GetOwnerID() != defenderID)
				continue;

			// Protect civilization settlements
			if (tile.GetBuilding() == Building::Settlement)
				continue;

			// Check neighboring attacker territory
			bool borderingAttacker =
				(x > 0 &&
					tiles[index - 1].GetOwnerID() == attackerID) ||

				(x < width - 1 &&
					tiles[index + 1].GetOwnerID() == attackerID) ||

				(y > 0 &&
					tiles[index - width].GetOwnerID() == attackerID) ||

				(y < height - 1 &&
					tiles[index + width].GetOwnerID() == attackerID);

			if (borderingAttacker)
			{
				availableTiles.push_back(index);
			}
		}
	}

	// Check available territory
	if (availableTiles.empty())
		return false;

	// Select random enemy territory
	static std::random_device rd;
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<int> location(
		0, static_cast<int>(availableTiles.size()) - 1);

	Tile& capturedTile =
		tiles[availableTiles[location(generator)]];

	// Cancel active construction
	capturedTile.SetActivity(TileActivity::None);
	capturedTile.SetTurnsRemaining(0);

	// Transfer territorial ownership
	capturedTile.SetOwnerID(attackerID);

	return true;
}

// Start house construction
bool World::StartHouseConstruction(int ownerID)
{
	return StartBuildingConstruction(ownerID, Building::House);
}

// Start barracks construction
bool World::StartBarracksConstruction(int ownerID)
{
	if (ownerID == 0)
		return false;

	// Find completed house
	for (Tile& tile : tiles)
	{
		if (tile.GetOwnerID() == ownerID &&
			tile.GetBuilding() == Building::House &&
			tile.GetActivity() == TileActivity::None)
		{
			// Convert house into military construction
			tile.SetBuilding(Building::None);
			tile.SetActivity(
				TileActivity::ConstructingBarracks);

			tile.SetTurnsRemaining(5);

			return true;
		}
	}

	return false;
}

// Start building construction
bool World::StartBuildingConstruction(int ownerID, Building building)
{
	if (ownerID == 0)
	{
		return false;
	}

	Terrain requiredTerrain;
	TileActivity constructionActivity;
	int constructionTurns;

	// Determine construction requirements
	switch (building)
	{
	case Building::House:
		requiredTerrain = Terrain::Grassland;
		constructionActivity = TileActivity::ConstructingHouse;
		constructionTurns = 3;
		break;

	case Building::Farm:
		requiredTerrain = Terrain::Grassland;
		constructionActivity = TileActivity::ConstructingFarm;
		constructionTurns = 3;
		break;

	case Building::LumberMill:
		requiredTerrain = Terrain::Grassland;
		constructionActivity = TileActivity::ConstructingLumberMill;
		constructionTurns = 3;
		break;

	case Building::Quarry:
		requiredTerrain = Terrain::Grassland;
		constructionActivity = TileActivity::ConstructingQuarry;
		constructionTurns = 3;
		break;

	case Building::Warehouse:
		requiredTerrain = Terrain::Grassland;
		constructionActivity = TileActivity::ConstructingWarehouse;
		constructionTurns = 3;
		break;

	default:
		return false;
	}

	// Track best construction location
	int bestIndex = -1;
	int bestScore = -1;

	// Find available construction tiles
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;
			Tile& tile = tiles[index];

			if (tile.GetOwnerID() == ownerID &&
				tile.GetTerrain() == requiredTerrain &&
				tile.GetBuilding() == Building::None &&
				tile.GetActivity() == TileActivity::None)
			{
				// Score nearby buildings
				int score = 0;

				for (int dy = -1; dy <= 1; dy++)
				{
					for (int dx = -1; dx <= 1; dx++)
					{
						int nx = x + dx;
						int ny = y + dy;

						if (nx >= 0 && nx < width &&
							ny >= 0 && ny < height)
						{
							int neighborIndex = ny * width + nx;

							if (tiles[neighborIndex].GetOwnerID() == ownerID &&
								tiles[neighborIndex].GetBuilding() != Building::None)
							{
								score++;
							}
						}
					}
				}

				// Score best construction location
				if (score > bestScore)
				{
					bestScore = score;
					bestIndex = index;
				}
			}
		}
	}

	// Begin construction at best location
	if (bestIndex != -1)
	{
		tiles[bestIndex].SetActivity(constructionActivity);
		tiles[bestIndex].SetTurnsRemaining(constructionTurns);

		return true;
	}

	return false;
}

// Update building construction
void World::UpdateConstruction()
{
	for (Tile& tile : tiles)
	{
		if (tile.GetActivity() == TileActivity::None)
			continue;

		int turns = tile.GetTurnsRemaining() - 1;
		tile.SetTurnsRemaining(turns);

		if (turns > 0)
			continue;

		switch (tile.GetActivity())
		{
		case TileActivity::ConstructingHouse:
			tile.SetBuilding(Building::House);
			break;

		case TileActivity::ConstructingFarm:
			tile.SetBuilding(Building::Farm);
			break;

		case TileActivity::ConstructingLumberMill:
			tile.SetBuilding(Building::LumberMill);
			break;

		case TileActivity::ConstructingQuarry:
			tile.SetBuilding(Building::Quarry);
			break;

		case TileActivity::ConstructingWarehouse:
			tile.SetBuilding(Building::Warehouse);
			break;

		case TileActivity::ConstructingBarracks:
			tile.SetBuilding(Building::Barracks);
			break;

		default:
			continue;
		}

		tile.SetActivity(TileActivity::None);
		tile.SetTurnsRemaining(0);
	}
}

// Count completed buildings
int World::CountBuildings(int ownerID, Building building) const
{
	int count = 0;

	for (const Tile& tile : tiles)
	{
		if (tile.GetOwnerID() == ownerID &&
			tile.GetBuilding() == building)
		{
			count++;
		}
	}

	return count;
}

// Check active construction projects
bool World::HasActiveConstruction(
    int ownerID,
    bool militaryConstruction) const
{
    for (const Tile& tile : tiles)
    {
        if (tile.GetOwnerID() != ownerID)
            continue;

        TileActivity activity = tile.GetActivity();

        // Check military construction
        if (militaryConstruction)
        {
            if (activity == TileActivity::ConstructingBarracks)
                return true;
        }
        else
        {
            // Check civilian construction
            if (activity == TileActivity::ConstructingHouse ||
                activity == TileActivity::ConstructingFarm ||
                activity == TileActivity::ConstructingLumberMill ||
                activity == TileActivity::ConstructingQuarry ||
                activity == TileActivity::ConstructingWarehouse)
            {
                return true;
            }
        }
    }

    return false;
}