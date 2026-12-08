#include "Game.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>

// Initialize game settings
Game::Game()
	: world(12, 8),
	playerCivilization(1, "Player Civilization"),
	enemyCivilization(2, "Enemy Civilization"),
	state(GameState::MainMenu),
	turn(1)
{
}

// Main game loop
void Game::Run()
{
	while (state != GameState::Exit)
	{
		switch (state)
		{
		case GameState::MainMenu:
			ShowMainMenu();
			break;

		case GameState::Playing:
			ShowGameMenu();
			break;

		case GameState::Exit:
			break;
		}
	}

	std::cout << "\nThanks for playing!\n";
}

// Display main menu
void Game::ShowMainMenu()
{
	std::system("cls");

	std::cout << "\n============================\n";
	std::cout << "   CIVILIZATION SIMULATOR\n";
	std::cout << "============================\n";

	std::cout << "1. New Game\n";
	std::cout << "0. Exit\n";

	int choice = GetMenuChoice(0, 1);

	switch (choice)
	{
	case 1:
		StartNewGame();
		break;

	case 0:
		state = GameState::Exit;
		break;
	}
}

// Select world size | generate world | reset game data
void Game::StartNewGame()
{
	std::system("cls");

	std::cout << "\n==============================\n";
	std::cout << "       SELECT WORLD SIZE\n";
	std::cout << "==============================\n";

	std::cout << "1. Small (12 x 8)\n";
	std::cout << "2. Medium (24 x 16)\n";
	std::cout << "3. Large (36 x 24)\n";
	std::cout << "4. Massive (48 x 32)\n";
	std::cout << "0. Return to Main Menu\n";

	int choice = GetMenuChoice(0, 4);

	switch (choice)
	{
	case 1:
		world.Resize(12, 8);
		break;

	case 2:
		world.Resize(24, 16);
		break;

	case 3:
		world.Resize(36, 24);
		break;

	case 4:
		world.Resize(48, 32);
		break;

	default:
		return;
	}

	world.Generate();

	// Reset civilizations
	playerCivilization.Reset();
	enemyCivilization.Reset();

	// Establish player settlement
	if (!world.PlaceSettlement(
		playerCivilization.GetOwnerID()))
	{
		std::cout << "Unable to place player settlement.\n";
		return;
	}

	// Establish enemy settlement
	if (!world.PlaceSettlement(
		enemyCivilization.GetOwnerID()))
	{
		std::cout << "Unable to place enemy settlement.\n";
		return;
	}

	turn = 1;
	state = GameState::Playing;

	std::cout << "\nA new world has been created.\n";
}

// Display world | stats | player options
void Game::ShowGameMenu()
{
	// Clear console
	std::system("cls");

	// Display game turn
	std::cout << "========================================\n";
	std::cout << "    AGE of CIVILIZATION | TURN: "
		<< turn << '\n';
	std::cout << "========================================\n";

	// Display world
	world.Display();

	// Map legend
	std::cout << "\033[38;2;70;130;230mPlayer"
		<< "\033[0m | "
		<< "\033[38;2;220;70;70mEnemy"
		<< "\033[0m | "
		<< "S: Settlement | C: Construction\n";

	// Civilization comparison
	playerCivilization.DisplayComparison(
		enemyCivilization, world);

	// Turn events
	std::cout << "\n--- TURN EVENTS ---\n";

	playerCivilization.DisplayCompactEvents();
	enemyCivilization.DisplayCompactEvents();

	// Player options
	std::cout << "\n1. Advance Turn"
		<< " | 2. Detailed Events"
		<< " | 3. Main Menu\n";

	int choice = GetMenuChoice(1, 3);

	switch (choice)
	{
	case 1:
		AdvanceTurn();
		break;

	case 2:
		playerCivilization.DisplayEvents();
		enemyCivilization.DisplayEvents();

		std::cout << "\nPress ENTER to return...";
		{
			std::string input;
			std::getline(std::cin, input);
		}
		break;

	case 3:
		state = GameState::MainMenu;
		break;
	}
}

// Advance time | update civilization
void Game::AdvanceTurn()
{
	++turn;

	// Update world construction
	world.UpdateConstruction();

	// Update civilizations
	playerCivilization.Update(world);
	enemyCivilization.Update(world);
}

// Validate player input
int Game::GetMenuChoice(int minimum, int maximum)
{
	std::string input;

	while (true)
	{
		std::cout << "\nEnter your choice: ";

		if (!std::getline(std::cin, input))
		{
			state = GameState::Exit;
			return -1;
		}

		try
		{
			size_t position;
			int choice = std::stoi(input, &position);

			// Validate input
			if (position != input.length())
			{
				throw std::invalid_argument("Invalid input.");
			}

			// Validate range
			if (choice < minimum || choice > maximum)
			{
				throw std::out_of_range("Invalid selection.");
			}

			return choice;
		}
		catch (const std::exception&)
		{
			std::cout << "Invalid selection. Try again.\n";
		}
	}
}