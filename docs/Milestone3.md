
# Age of Civilization — Milestone 3

**Developer:** Andrew Machnik  
**Course:** COS1  
**Development Period:** December 7–13, 2026 

## 1. Development Overview

The primary focus of Week 3 was expanding Age of Civilization through military development, dice-based combat, territorial conquest, and improvements to the existing code structure.

Following the feedback received from Milestone 2, I also focused on correcting menu navigation, improving input validation, and reducing the Civilization class by separating its functionality into specialized systems.

## 2. New Features

### Military System

- Implemented an independent Military class to manage military units, barracks, recruitment, and military construction.
    
- Added barracks construction as a player-controlled option.
    
- Established construction requirements involving wood, stone, population, and existing housing.
    
- Implemented a recruitment system that converts civilian population into military units.
    
- Added military statistics and construction progress to the civilization display.
    
- Implemented autonomous military development for the enemy civilization.
    

### Dice-Based Combat

- Created an independent Combat class to manage battles between civilizations.
    
- Implemented randomized six-sided dice rolls based on available military units, with a maximum of five dice per civilization.
    
- Sorted dice rolls from highest to lowest before comparing results.
    
- Implemented military casualties based on individual dice comparisons.
    
- Established that tied dice rolls favor the defender.
    
- Added attacker victories, defender victories, and stalemates as possible battle outcomes.
    
- Implemented combat result displays showing dice rolls, comparisons, casualties, and battle outcomes.
    
- Added player-controlled attacks and autonomous enemy attacks.
    
- Limited each civilization to initiating one attack per turn.
    

### Territorial Conquest

- Implemented shared territorial border detection.
    
- Added the ability to capture enemy territory following a successful territorial battle.
    
- Implemented the transfer of completed buildings when territory changes ownership.
    
- Added synchronization between territorial ownership, building statistics, housing capacity, and resource storage.
    
- Implemented the cancellation of unfinished construction when its territory is captured.
    
- Protected civilization settlement tiles from territorial capture.
    
- Separated military engagements from territorial battles, allowing civilizations to engage in military combat without sharing a border.
    

## 3. Refactoring and Code Quality

### Civilization Class Refactoring

One of the primary improvements during Week 3 was reducing the size and responsibilities of the Civilization class. Previously, the class was responsible for managing several different systems, making the code increasingly difficult to navigate and maintain.
#### ResourceSystem

- Manages food, wood, and stone.
    
- Handles resource gathering and consumption.
    
- Manages resource storage capacities.
    
- Handles resource modifications and construction expenses.
    
- Records previous resource statistics for turn-by-turn comparisons.
    

#### ConstructionSystem

- Manages civilian building construction.
    
- Tracks completed buildings and construction activity.
    
- Calculates housing capacity.
    
- Manages autonomous construction decisions.
    
- Synchronizes building statistics following territorial changes.
    

#### Military

- Manages military units and barracks.
    
- Handles military construction requirements and recruitment.
    
- Controls autonomous enemy military development.
    
- Manages military casualties and barracks synchronization.
    

#### CivilizationDisplay

- Separates civilization display functionality from the primary simulation logic.
    
- Handles individual civilization statistics.
    
- Displays side-by-side civilization comparisons.
    
- Manages detailed and compact turn-event displays.
    

#### PopulationSystem

- Manages civilian population and previous population statistics.
    
- Handles population growth and decline.
    
- Enforces housing capacity restrictions.
    
- Manages population changes resulting from resource shortages and other simulation events.
    

These changes allow the Civilization class to coordinate its individual systems instead of directly managing every responsibility.

During the final refactoring stage alone, Civilization.cpp was reduced from approximately 562 lines to 301 lines, representing a reduction of approximately 46%.

### Independent Combat System

Combat functionality was placed in a separate class rather than adding additional responsibilities to the Civilization or Military classes.

This separation allows military management, battle calculations, and overall game progression to remain independent while still communicating when necessary.

## 4. System Design Improvements

Week 3 introduced a more modular approach to the application's architecture through class composition and separation of responsibilities.

The updated structure allows each system to manage its own data and functionality.

- Game manages the overall simulation, game states, menus, turn progression, and combat integration.
    
- Civilization coordinates the individual systems belonging to each civilization.
    
- ResourceSystem manages resources.
    
- ConstructionSystem manages civilian construction.
    
- Military manages military development and units.
    
- Combat calculates and displays battle results.
    
- CivilizationDisplay manages civilization-related console output.
    
- PopulationSystem manages civilian population.
    
- World manages territorial ownership, border detection, and territorial capture.
    

This structure improves readability, simplifies debugging, and reduces the amount of code that must be modified when improving an individual system.

## 5. Input Validation Improvements

Following instructor feedback and the updated input validation approach demonstrated in class, I improved the application's menu input validation.

The updated validation system:

- Uses a reusable GetMenuChoice function.
    
- Reads complete input using std::getline.
    
- Converts numerical input using std::stoi.
    
- Tracks the number of characters processed during conversion.
    
- Rejects partially valid numerical input containing additional characters.
    
- Rejects selections outside the available menu range.
    
- Uses try/catch exception handling to manage invalid input.
    
- Handles the end of the input stream.
    
- Removes reliance on cin.clear() and cin.ignore() patterns for menu validation.
    

I also corrected gameplay menu navigation so that displayed menu options correspond with the accepted input range.

These changes improve application stability and reduce duplicated input validation logic.

## 6. Testing and Debugging

Throughout Week 3, I tested new functionality and reviewed existing systems following the refactoring process.

Testing and debugging focused on:

- Gameplay menu navigation and input validation.
    
- Resource management following refactoring.
    
- Autonomous civilian construction.
    
- Barracks construction and military recruitment.
    
- Autonomous enemy military development.
    
- Randomized dice rolls and military casualty calculations.
    
- Defender advantages during tied dice comparisons.
    
- Territorial border detection.
    
- Military engagements between civilizations without shared borders.
    
- Territorial conquest and building synchronization.
    
- Application startup and game progression following refactoring.
    

One issue encountered during combat development involved requiring civilizations to share a territorial border before engaging in combat. This prevented military engagements on larger maps when civilizations were separated by significant distances.

The combat system was updated to allow military engagements without shared borders while restricting territorial capture to civilizations with adjacent territory.

Another issue involved an input statement remaining active outside a commented combat testing section. This caused the application to wait for input before displaying the main menu. The remaining testing statements were commented out while retaining the original testing code for reference.

## 7. Challenges

The primary challenge this week was expanding the application's functionality while maintaining an organized and manageable code structure.

Separating existing functionality into independent classes required careful consideration of how resources, population, construction, military units, and territorial ownership communicate with one another.

Another challenge involved integrating combat into the existing simulation without disrupting autonomous civilization development or allowing invalid territorial captures.

Extended simulation testing also revealed opportunities to improve autonomous construction priorities and resource balancing. These improvements will be addressed during the final development week.

## 8. Accomplishments

- Implemented military development and recruitment.
    
- Added autonomous enemy military behavior.
    
- Implemented dice-based combat and military casualties.
    
- Added territorial conquest and captured-building synchronization.
    
- Corrected gameplay menu navigation.
    
- Improved reusable input validation with processed-character tracking.
    
- Refactored the Civilization class into specialized systems.
    
- Improved overall code organization and maintainability.
    
- Continued testing and debugging throughout development.
    
- Updated GitHub Issues and the Project Board to reflect development progress.
    

## 9. Next Steps

The primary goal for Week 4 is to complete the core gameplay experience and prepare Age of Civilization for final submission.

Remaining development priorities include:

- Implementing victory and defeat conditions.
    
- Improving food production and consumption balancing.
    
- Incorporating military units into food consumption calculations.
    
- Improving autonomous construction priorities.
    
- Refining gameplay menu presentation.
    
- Completing final gameplay testing and debugging.
    

Additional features will only be considered if sufficient development time remains after the core gameplay requirements have been completed.

## 10. Milestone Summary

Milestone 3 significantly expanded Age of Civilization by introducing military development, combat, and territorial conquest while improving the organization of the existing application.

The refactoring process established a more modular foundation, allowing individual systems to be maintained and improved independently. The updated input validation also addressed instructor feedback and improved the reliability of player interaction.

The project is now positioned to enter its final development week, with the remaining focus placed on gameplay balancing, victory and defeat conditions, and final testing.