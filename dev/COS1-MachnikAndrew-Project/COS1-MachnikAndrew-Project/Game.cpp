#include "Combat.h"
#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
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
	/*
	// Combat testing
	Combat combat;
	std::cout << "\nTEST 1: 5 vs 5\n";
	combat.DisplayResults(
		combat.ResolveBattle(5, 5));

	std::cout << "\nTEST 2: 15 vs 3\n";
	combat.DisplayResults(
		combat.ResolveBattle(15, 3));

	std::cout << "\nTEST 3: 2 vs 2\n";
	combat.DisplayResults(
		combat.ResolveBattle(2, 2));

	std::cout << "\nTEST 4: 5 vs 0\n";
	combat.DisplayResults(
		combat.ResolveBattle(5, 0));

	std::cout << "\nTEST 5: 0 vs 5\n";
	combat.DisplayResults(
		combat.ResolveBattle(0, 5));

	std::cout << "\nPress ENTER to continue...";

	std::string testInput;
	std::getline(std::cin, testInput);
	*/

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

		case GameState::Victory:
		case GameState::Defeat:
		case GameState::Draw:
			ShowGameOutcome();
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
	std::cout << "   AGE OF CIVILIZATION\n";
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

	// Reset game progression
	turn = 1;

	// Reset combat turn status
	playerAttacked = false;
	enemyAttacked = false;

	/*
	// Game outcome testing

	// Victory test
	enemyCivilization.ModifyPopulation(
		-enemyCivilization.GetPopulation());

	CheckGameOutcome();

	// Defeat test
	playerCivilization.ModifyPopulation(
		-playerCivilization.GetPopulation());

	CheckGameOutcome();

	// Draw test
	playerCivilization.ModifyPopulation(
		-playerCivilization.GetPopulation());

	enemyCivilization.ModifyPopulation(
		-enemyCivilization.GetPopulation());

	CheckGameOutcome();
	*/

	// Begin gameplay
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
		<< "S: Settlement | C: Construction | B: Barracks\n";
	std::cout << "H: House | F: Farm | L: Lumber Mill"
		<< " | Q: Quarry | W: Warehouse\n";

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

	// Military construction option
	std::cout << "4. Build Barracks";

	if (!playerCivilization.CanBuildBarracks())
	{
		std::cout << " (Unavailable)";
	}

	std::cout << " | ";

	// Military combat option
	std::cout << "5. Attack Enemy";

	if (!CanAttack(
		playerCivilization,
		enemyCivilization,
		playerAttacked))
	{
		std::cout << " (Unavailable)";
	}

	std::cout << " | 6. Player Intervention\n";

	int choice = GetMenuChoice(1, 6);

	switch (choice)
	{
	case 1:
	{
		AdvanceTurn();
		break;
	}

	case 2:
	{
		// Display detailed turn events
		playerCivilization.DisplayEvents();
		enemyCivilization.DisplayEvents();

		std::cout << "\nPress ENTER to continue...";

		std::string input;
		std::getline(std::cin, input);

		break;
	}

	case 3:
	{
		state = GameState::MainMenu;
		break;
	}

	case 4:
	{
		// Construct military barracks
		if (playerCivilization.BuildBarracks(world))
		{
			std::cout << "\nBarracks construction started!\n";
			std::cout << "Construction will take 5 turns.\n";
		}
		else
		{
			std::cout << "\nUnable to construct barracks.\n";

			std::cout << "Requirements:\n"
				<< "- 100 Wood\n"
				<< "- 75 Stone\n"
				<< "- More than 10 Population\n"
				<< "- At least 1 Completed House\n"
				<< "- No Active Military Construction\n";
		}

		std::cout << "\nPress ENTER to continue...";

		std::string input;
		std::getline(std::cin, input);

		break;
	}

	case 5:
	{
		// Validate player combat
		if (CanAttack(
			playerCivilization,
			enemyCivilization,
			playerAttacked))
		{
			ExecuteAttack(
				playerCivilization,
				enemyCivilization,
				playerAttacked);

			CheckGameOutcome();
		}
		else
		{
			std::cout << "\nUnable to attack enemy civilization.\n";

			std::cout << "Requirements:\n"
				<< "- At least 1 Completed Barracks\n"
				<< "- At least 1 Military Unit\n"
				<< "- Both Civilizations Surviving\n"
				<< "- No Previous Attack This Turn\n";

			std::cout << "\nPress ENTER to continue...";

			std::string input;
			std::getline(std::cin, input);
		}

		break;
	}
	case 6:
	{
		ShowInterventionMenu();
		break;
	}
	}
}

// Select the next civilian construction project
void Game::ShowInterventionMenu()
{
	std::cout << "\n--- PLAYER INTERVENTION ---\n";

	std::cout << "Choose the next civilian construction project.\n";
	std::cout << "Existing construction must finish first.\n";

	std::cout << "1. House (10 Wood, 5 Stone)\n";
	std::cout << "2. Farm (15 Wood, 5 Stone)\n";
	std::cout << "3. Lumber Mill (20 Wood, 10 Stone)\n";
	std::cout << "4. Quarry (15 Wood, 10 Stone)\n";
	std::cout << "5. Warehouse (25 Wood, 20 Stone)\n";
	std::cout << "6. Cancel request / restore automatic priorities\n";
	std::cout << "0. Return without changes\n";

	int choice = GetMenuChoice(0, 6);

	if (choice <= 0)
		return;

	Building requestedBuilding = Building::None;

	switch (choice)
	{
	case 1:
		requestedBuilding = Building::House;
		break;

	case 2:
		requestedBuilding = Building::Farm;
		break;

	case 3:
		requestedBuilding = Building::LumberMill;
		break;

	case 4:
		requestedBuilding = Building::Quarry;
		break;

	case 5:
		requestedBuilding = Building::Warehouse;
		break;

	case 6:
		break;
	}

	// Replace or cancel the previous request
	playerCivilization.RequestConstruction(requestedBuilding);

	if (choice == 6)
		std::cout << "\nAutomatic construction priorities restored.\n";
	else
		std::cout << "\nConstruction request saved.\n";

	std::cout << "Press ENTER to continue...";

	std::string input;
	std::getline(std::cin, input);
}

// Advance time | update civilization
void Game::AdvanceTurn()
{
	++turn;

	// Reset combat turn status
	playerAttacked = false;
	enemyAttacked = false;

	// Update world construction
	world.UpdateConstruction();

	// Update civilizations
	playerCivilization.Update(world);
	enemyCivilization.Update(world);

	// Check civilization survival
	if (CheckGameOutcome())
	{
		return;
	}

	// Manage enemy military
	enemyCivilization.ManageMilitary(world);

	// Manage enemy combat
	ManageEnemyCombat();

	// Check post-combat survival
	CheckGameOutcome();
}

// Check victory and defeat conditions
bool Game::CheckGameOutcome()
{
	bool playerCollapsed =
		playerCivilization.GetPopulation() <= 0;

	bool enemyCollapsed =
		enemyCivilization.GetPopulation() <= 0;

	// Mutual civilization collapse
	if (playerCollapsed && enemyCollapsed)
	{
		state = GameState::Draw;
	}

	// Player civilization defeated
	else if (playerCollapsed)
	{
		state = GameState::Defeat;
	}

	// Enemy civilization defeated
	else if (enemyCollapsed)
	{
		state = GameState::Victory;
	}

	// Both civilizations surviving
	else
	{
		return false;
	}

	return true;
}

// Display final game outcome
void Game::ShowGameOutcome()
{
	std::system("cls");

	std::cout << "========================================\n";
	std::cout << "          AGE of CIVILIZATION\n";
	std::cout << "========================================\n";

	// Display game result
	switch (state)
	{
	case GameState::Victory:
		std::cout << "\nVICTORY!\n";
		std::cout << "The enemy civilization has collapsed.\n";
		break;

	case GameState::Defeat:
		std::cout << "\nDEFEAT!\n";
		std::cout << "Your civilization has collapsed.\n";
		break;

	case GameState::Draw:
		std::cout << "\nDRAW!\n";
		std::cout << "Both civilizations have collapsed.\n";
		break;

	default:
		return;
	}

	// Display final turn
	std::cout << "\nTurns Survived: "
		<< turn << '\n';

	// Display final world
	std::cout << "\n--- FINAL WORLD ---\n";

	world.Display();

	// Display final civilization statistics
	playerCivilization.DisplayComparison(
		enemyCivilization, world);

	// Display final events
	playerCivilization.DisplayEvents();
	enemyCivilization.DisplayEvents();

	// Display game options
	std::cout << "\n1. Return to Main Menu\n";
	std::cout << "0. Exit Game\n";

	int choice = GetMenuChoice(0, 1);

	if (choice == 1)
	{
		state = GameState::MainMenu;
	}
	else
	{
		state = GameState::Exit;
	}
}

// Validate military attack
bool Game::CanAttack(
	const Civilization& attacker,
	const Civilization& defender,
	bool hasAttacked) const
{
	// Validate combat availability
	if (hasAttacked ||
		attacker.GetPopulation() <= 0 ||
		defender.GetPopulation() <= 0 ||
		attacker.GetBarracks() <= 0 ||
		attacker.GetMilitaryUnits() <= 0)
	{
		return false;
	}

	return true;
}

// Execute military attack
void Game::ExecuteAttack(
	Civilization& attacker,
	Civilization& defender,
	bool& hasAttacked)
{
	// Validate attack requirements
	if (!CanAttack(attacker, defender, hasAttacked))
	{
		std::cout << "\nAttack unavailable.\n";
		return;
	}

	// Record military attack
	hasAttacked = true;

	// Determine combat type
	bool territorialBattle = world.HasSharedBorder(
		attacker.GetOwnerID(),
		defender.GetOwnerID());

	// Determine civilian vulnerability
	bool undefendedCivilization =
		defender.GetMilitaryUnits() == 0;

	// Resolve military combat
	CombatResult result = combat.ResolveBattle(
		attacker.GetMilitaryUnits(),
		defender.GetMilitaryUnits());

	// Apply military casualties
	attacker.RemoveMilitaryUnits(
		result.attackerLosses);

	defender.RemoveMilitaryUnits(
		result.defenderLosses);

	// Display participating civilizations
	std::cout << "\n" << attacker.GetName()
		<< " attacks " << defender.GetName()
		<< "!\n";

	// Display combat type
	if (territorialBattle)
	{
		std::cout << "\nCombat Type: Territorial Battle\n";
	}
	else
	{
		// Identify attacks against undefended civilizations
		if (undefendedCivilization)
		{
			std::cout << "\nCombat Type: Attack on Undefended Civilization\n";
		}
		else
		{
			std::cout << "\nCombat Type: Military Engagement\n";
		}

		std::cout << "No territory at stake.\n";
	}

	// Display combat results
	combat.DisplayResults(result);

	// Record combat events
	attacker.AddTurnEvent(
		"Attacked " + defender.GetName() +
		" | Units lost: " +
		std::to_string(result.attackerLosses));

	defender.AddTurnEvent(
		"Attacked by " + attacker.GetName() +
		" | Units lost: " +
		std::to_string(result.defenderLosses));

	// Capture enemy territory
	if (territorialBattle &&
		result.outcome == CombatOutcome::AttackerVictory)
	{
		if (world.CaptureTerritory(
			attacker.GetOwnerID(),
			defender.GetOwnerID()))
		{
			// Synchronize civilization statistics
			attacker.SynchronizeTerritory(world);
			defender.SynchronizeTerritory(world);

			std::cout << "\n"
				<< attacker.GetName()
				<< " captured enemy territory!\n";

			attacker.AddTurnEvent(
				"Captured enemy territory!");

			defender.AddTurnEvent(
				"Lost territory to " +
				attacker.GetName() + ".");
		}
		else
		{
			std::cout
				<< "\nNo eligible territory to capture.\n";
		}
	}

	// Apply civilian casualties to an undefended civilization
	if (undefendedCivilization &&
		result.outcome == CombatOutcome::AttackerVictory)
	{
		int civilianLosses = std::min(
			attacker.GetMilitaryUnits(),
			defender.GetPopulation());

		// Reduce civilian population
		defender.ModifyPopulation(-civilianLosses);

		// Display civilian casualties
		std::cout << "\nCivilian Casualties: "
			<< civilianLosses << '\n';

		std::cout << "Remaining " << defender.GetName()
			<< " Population: "
			<< defender.GetPopulation() << '\n';

		// Record civilian casualties
		attacker.AddTurnEvent(
			"Enemy civilian casualties: " +
			std::to_string(civilianLosses));

		defender.AddTurnEvent(
			"Lost " + std::to_string(civilianLosses) +
			" civilians during an attack.");
	}

	// Display remaining military units
	std::cout << "\nRemaining Military Units:\n";

	std::cout << attacker.GetName()
		<< ": " << attacker.GetMilitaryUnits()
		<< '\n';

	std::cout << defender.GetName()
		<< ": " << defender.GetMilitaryUnits()
		<< '\n';

	// Return to gameplay
	std::cout << "\nPress ENTER to continue...";

	std::string input;
	std::getline(std::cin, input);
}

// Manage autonomous enemy combat
void Game::ManageEnemyCombat()
{
	// Validate enemy attack requirements
	if (!CanAttack(
		enemyCivilization,
		playerCivilization,
		enemyAttacked))
	{
		return;
	}

	// Retrieve military statistics
	int enemyUnits =
		enemyCivilization.GetMilitaryUnits();

	int playerUnits =
		playerCivilization.GetMilitaryUnits();

	// Attack undefended territory along a shared border
	if (playerUnits == 0 &&
		world.HasSharedBorder(
			enemyCivilization.GetOwnerID(),
			playerCivilization.GetOwnerID()))
	{
		ExecuteAttack(
			enemyCivilization,
			playerCivilization,
			enemyAttacked);

		return;
	}

	// Protect smaller military forces
	if (enemyUnits < 5)
		return;

	// Determine attack probability
	int attackChance = 15;

	if (playerUnits > 0 && enemyUnits >= playerUnits)
	{
		attackChance = 50;
	}

	// Generate attack decision
	static std::random_device rd;
	static std::mt19937 generator(rd());

	std::uniform_int_distribution<int> decision(1, 100);

	if (decision(generator) <= attackChance)
	{
		ExecuteAttack(
			enemyCivilization,
			playerCivilization,
			enemyAttacked);
	}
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