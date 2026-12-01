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
			if (tiles[index].GetActivity() == TileActivity::ConstructingHouse ||
				tiles[index].GetBuilding() == Building::House)
			{
				std::cout << tiles[index].GetColor()
					<< tiles[index].GetSymbol()
					<< "\033[0m";
			}
			else if (tiles[index].GetBuilding() == Building::Settlement)
			{
				std::cout << "\033[48;2;150;0;150m"
					<< "S "
					<< "\033[0m";
			}
			else if (tiles[index].GetOwnerID() != 0)
			{
				std::cout << "\033[48;2;210;180;70m"
					<< "  "
					<< "\033[0m";
			}
			else
			{
				std::cout << tiles[index].GetColor()
					<< "  "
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
	std::uniform_int_distribution<int> radius(1, 3);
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
	int regionCount = width * height / 60 + 1;
	if (regionCount < 3)
	{
		regionCount = 3;
	}

	std::discrete_distribution<int> terrainType(
		{ 50, 30, 20 }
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
				if (distance<= boundaryVariation(generator))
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

	// Make all terrain types appear
	Terrain requiredTerrain[] =
	{
		Terrain::Grassland,
		Terrain::Forest,
		Terrain::Water,
		Terrain::Mountain
	};

	for (Terrain terrain : requiredTerrain)
	{
		if (CountTerrain(terrain) == 0)
		{
			for (Tile& tile : tiles)
			{
				if (CountTerrain(tile.GetTerrain()) > 1)
				{
					tile.SetTerrain(terrain);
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
bool World::ExpandTerritory(int ownerID)
{
	std::vector<int> validTiles;

	// Find available neighbor tiles
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			int index = y * width + x;

			if (tiles[index].GetOwnerID() != 0 ||
				tiles[index].GetTerrain() != Terrain::Grassland ||
				tiles[index].GetBuilding() != Building::None)
			{
				continue;
			}

			// Check neighboring ownership
			bool adjacent =
				(x > 0 && tiles[index - 1].GetOwnerID() == ownerID) ||
				(x < width - 1 && tiles[index + 1].GetOwnerID() == ownerID) ||
				(y > 0 && tiles[index - width].GetOwnerID() == ownerID) ||
				(y < height - 1 && tiles[index + width].GetOwnerID() == ownerID);

			if (adjacent)
			{
				validTiles.push_back(index);
			}
		}
	}

	// Check for expansion opporturnities
	if (validTiles.empty())
	{
		return false;
	}

	// Select random territory
	std::random_device rd;
	std::mt19937 generator(rd());

	std::uniform_int_distribution<int> location(
		0, static_cast<int>(validTiles.size()) - 1
	);

	int index = validTiles[location(generator)];

	// Claim territory
	tiles[index].SetOwnerID(ownerID);

	return true;
}

// Start house construction
bool World::StartHouseConstruction(int ownerID)
{
	if (ownerID == 0)
	{
		return false;
	}

	for (Tile& tile : tiles)
	{
		if (tile.GetOwnerID() == ownerID &&
			tile.GetTerrain() == Terrain::Grassland &&
			tile.GetBuilding() == Building::None &&
			tile.GetActivity() == TileActivity::None)
		{
			tile.SetActivity(TileActivity::ConstructingHouse);
			tile.SetTurnsRemaining(3);

			return true;
		}
	}

	return false;
}

// Update active construction
void World::UpdateConstruction()
{
	for (Tile& tile : tiles)
	{
		if (tile.GetActivity() == TileActivity::ConstructingHouse)
		{
			int remaining = tile.GetTurnsRemaining() - 1;

			tile.SetTurnsRemaining(remaining);

			if (remaining <= 0)
			{
				tile.SetBuilding(Building::House);
				tile.SetActivity(TileActivity::None);
				tile.SetTurnsRemaining(0);
			}
		}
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