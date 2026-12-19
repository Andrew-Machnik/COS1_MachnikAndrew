
# Age of Civilization — Milestone 4

**Developer:** Andrew Machnik
## 1. Development Overview

The primary focus of the final development week was completing
the core gameplay experience, improving simulation balancing,
introducing additional player control, and preparing Age of
Civilization for final submission.

Development focused on improving existing systems rather than
introducing additional large-scale features.

## 2. New Features

### Victory, Defeat, and Draw Conditions

- Implemented definitive game outcome conditions.
- Added dedicated victory, defeat, and draw game states.
- Integrated civilization survival checks into turn progression.
- Integrated survival checks following military combat.
- Created a final outcome screen displaying the world,
  civilization statistics, and final turn events.
- Reset game outcome information when starting a new simulation.

### Civilization Survival

- Incorporated civilian and military populations into food
  consumption calculations.
- Reduced natural food production.
- Adjusted farm production bonuses.
- Implemented consistent civilian population decline during
  food shortages.
- Established food reserve requirements for population growth.
- Prevented collapsed civilizations from continuing development.

### Autonomous Construction Improvements

- Implemented population-based building requirements.
- Improved farm construction priorities based on food demand.
- Improved housing construction priorities.
- Added population-based lumber mill and quarry requirements.
- Restricted excessive warehouse construction.
- Refactored construction initiation into a reusable function.
- Improved resource validation and construction cost deduction.

### Player Intervention

- Added a dedicated player intervention menu.
- Allowed players to request specific civilian buildings.
- Implemented construction request queuing.
- Allowed players to replace or cancel pending requests.
- Preserved existing construction requirements and durations.
- Integrated player requests into autonomous construction.

### Military Combat Improvements

- Allowed military attacks against undefended civilizations.
- Implemented civilian casualties following successful attacks
  against undefended civilizations.
- Allowed military engagements without shared territorial borders.
- Preserved territorial adjacency requirements for conquest.
- Improved autonomous enemy attack decisions.
- Maintained the restriction of one initiated attack per
  civilization per turn.

## 3. Gameplay Presentation

- Updated the gameplay menu to include player intervention.
- Expanded the map legend to identify civilian buildings.
- Improved construction request feedback.
- Added final game outcome displays.

## 4. Code Quality and Organization

The final milestone continued building upon the modular
architecture established during previous development weeks.

The primary files modified this week included:

- Game.cpp
- Game.h
- Civilization.cpp
- Civilization.h
- ConstructionSystem.cpp
- ConstructionSystem.h
- ResourceSystem.cpp
- ResourceSystem.h
- PopulationSystem.cpp

Construction initiation was consolidated into a reusable
function to reduce duplicated code.

Existing systems were expanded while maintaining their
individual responsibilities.

## 5. Testing and Debugging

Testing focused on:

- Victory, defeat, and draw conditions.
- Civilian and military food consumption.
- Population growth and starvation.
- Autonomous construction priorities.
- Construction requirements and resource deduction.
- Player construction requests.
- Construction request replacement and cancellation.
- Military combat against defended civilizations.
- Military combat against undefended civilizations.
- Territorial conquest restrictions.
- Gameplay menu navigation.
- Overall simulation progression.

One issue discovered during testing prevented players
from attacking civilizations without military units.

This issue made completing a simulation unnecessarily
difficult because undefended civilizations could survive
until natural population decline occurred.

The combat system was updated to allow attacks against
undefended civilizations while maintaining the requirements
for territorial conquest.

## 6. Challenges

The primary challenge during the final development week
was balancing the relationships between resource production,
food consumption, population growth, military development,
and autonomous construction.

Another challenge involved introducing player intervention
without disrupting autonomous civilization behavior.

Integrating victory and defeat conditions also required
careful consideration of when civilization survival should
be evaluated throughout gameplay.

## 7. Accomplishments

- Implemented definitive game outcome conditions.
- Improved resource production and consumption balancing.
- Incorporated military populations into food consumption.
- Improved autonomous construction priorities.
- Corrected excessive warehouse development.
- Implemented player-controlled construction requests.
- Improved military combat against undefended civilizations.
- Expanded gameplay presentation.
- Completed the final gameplay recording.

## 8. Future Development

Although the core simulation is complete, several planned
features remain available for future development.

- Territory-based resource gathering.
- Expanded environmental interaction.
- Civilization advancement.
- Wildlife simulation.
- Save and load functionality.
- Player profiles.
- Player statistics and achievements.
- Belief-based player abilities.
- Expanded interactive map legend.

These features were deferred to prioritize completing
and testing the core gameplay experience.

## 9. Final Project Summary

Age of Civilization began as a basic console application
with randomized terrain generation and gradually developed
into a turn-based civilization simulation.

Throughout the four development weeks, the project expanded
to include autonomous civilization development, resource
management, population management, construction, environmental
events, military development, dice-based combat, territorial
conquest, player intervention, and definitive game outcomes.

The project also provided experience with object-oriented
programming, inheritance, polymorphism, smart pointers,
exception handling, class composition, debugging, refactoring,
and version control.

The final application provides a playable foundation that
can continue to be expanded beyond the scope of this course.