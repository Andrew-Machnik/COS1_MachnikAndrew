# Project & Portfolio 1

Andrew Machnik

Hello my name is Andrew Machnik. I am a student from Golden, CO. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

## 📢  Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week

🌵 Challenges - What problems did I have & how I'm addressing them

🏆 Accomplishments - What is something I "leveled up" on this week

🔮 Next Steps - What I plan to prioritize and do next

### Week 1

11/23/26:
Overview: I began working on a turn-based civilization simulation game. I wanted to create some sort of Age of Empires meets Civilization meets Godus with some generic builder feels in there. I created the initial World and Tile classes so far. 
Challenges: I am using Obsidian for the first time, and I am using a lot more of GitHub than ever before.
Accomplishments: 
I added the initial class structures and committed / pushed both to the newly created repo.
Next Steps: Next, I plan to create randomized terrain tile generation, a main menu, and hopefully the rest of the game.

11/24:
Overview: Continued work on my simulation project. Added lots to make the game work smoothly.
Challenges: AdvanceTurn mechanic was tricky
Accomplishments:
Added random terrain generation
Created Game class
Added Main Menu
Added Turns - with counter
Next Steps: Make the world look better... add the Civilization class. Figure out population and resources.

11/25:
Overview: Continued working. Focused on civilization, population, and resources
Challenges: Balancing population growth and decline. Also, randomizing resource production from turn-to-turn
Accomplishments:
Created Civilization class
Added food, wood, and stone production
	Added food consumption
Added population growth and decline
Randomized resource production
Added population status messages
Next steps: Add world sizes, improve the terrain generation, and make the console app look better (easier to read)

11/26:
Overview: Working on world generation, resource management, and console appearance
Challenges: Balancing resource production across world size.
	Larger worlds produce too many resources
		Wood and stone have no true purpose outside of consumption right now
Accomplishments:
Added selectable world sizes
Improved terrain generation
	Changed the look to colors
	Added "grouped" regions
Added population-based resource production limits
Added wood and stone consumption
Next steps: Improve console layout and readability, display resource changes between turns, and FIX THE RESOURCE BALANCING ISSUE

11/26 (pt. 2)
Overview: Tried to fix the resource balancing issues.
Challenges: The resource balancing issues (while wood and stone have no real purpose). Still have excessive population and resource growth...
Accomplishments:
Added total tile calculations
Added terrain density calculations
Added dynamic resource scaling
	Adjusted wood gathering efficiency
Added finite terrain production limits
Next Steps: Improve console layout and readability, display resource changes between turns, FIX THE RESOURCE BALANCING (after resources are given a purpose), and add civilization development

11/27
Overview: Improved console layout, civilization statistics, turn events, and procedural world generation (improved current build)
Challenges: Aligning the civilization stats, figuring out the random terrain creation equations, and resource balancing problem still remains
Accomplishments:
Improved console layout / readability
Updated console to have sectional headings
Added civilization stats,
Updates for population and resources between turns
Added turn event section
	Population and resource updates
Improved procedural terrain generation

11/28
Overview: Began developing the civilization system with layered world tiles, civilization starting locations, territorial ownership, and auto territorial expansion
Challenges: Figuring out how to expand the tile system without removing the original system
Calculating neighboring tile positions within a one-dimensional vector in a two-dimensional world
	Ensuring that the expansion does not exceed the boundaries of the map OR connect opposite edges of the map
	** Calculating neighboring tile positions with world coordinates and vector indexes **
		Event message appearing without territory being claimed
Accomplishments:
Added building types
Added civilization ownership
Added terrain activities and durations
Implemented civilization starting points
Added population-based territory expansion
Implemented neighboring tile detection
	Used gold for claimed territory
Fixed territory expansion logic
Next Steps: Implement forest clearing, mountain excavation, auto construction, housing, and functional resource production buildings

11/29
Overview: Implemented autonomous construction, housing capacity, and the connection between population growth and territorial expansion
Challenges: Found bugs when testing new additions
	Specifically territorial expansion, housing demand, and resources available
Accomplishments:
Implemented housing constuction
Added construction progress and completion
Implemented housing capacity limits
Connected population growth to available housing
Connected construction to territorial ownership
Made construction cost wood and stone resources
Updated civilization stats & turn events
Next Steps: Improve territorial expansion to account for civilization needs, fix housing construction, improve resource gathering and consumption, and add additional functional buildings

### Week 2

12/1
Overview: Continued working on civilization expansion, housing construction, and intelligent building placement. Began working on fixes for project (population growth and available housing)
Challenges: Civilization occasionally struggled to find housing. Building placement & territorial expansion also require improvements
Accomplishments:
Improved territorial expansion
Implemented minimum terrain requirements
	Reduced wood consumption
	Removed passive stone consumption
Added housing-driven territorial expansion
Implemented intelligent housing placement based on nearby buildings
	Corrected tile indexing & population location selection
Next Steps: Expand the construction system to support multiple building types, implement building-based resource production, and improve auto civilization development

12/2
Overview: Expanded the building system, implemented multiple buildings, and improved map readability
Challenges: Multiple display conditions that prevented buildings from appearing properly, adding multiple building types, and balancing autonomous construction
Accomplishments:
Expanded construction system to support multiple buildings
Implemented autonomous building construction & production bonuses
	Added resource storage capacities
Added building statistics and construction events
Corrected construction / building display logic
Implemented building symbols
Improved terrain appearance
Next Steps: Continue autonomous civilization development, improve construction priorities, investigate construction tracking, and balance resource production / consumption

12/3
Overview: Implemented random environmental events using inheritance and polymorphism
Challenges: Resource balancing... balancing resource production, consumption, population growth, and environmental event severity
Accomplishments:
Created WorldEvent base class
	Implemented Drought, Wildfire, and Earthquake derived classes
Implemented smart pointers and runtime polymorphism
Integrated random world events into the sim
Next Steps: Begin second civilization architecture and enemy civilization development

12/4:
Overview: Improved resource production and territorial expansion. Established an independent enemy civilization
Challenges: Resource balancing... Separating civilization ownership, and ensuring construction progresses correctly for both civilizations
Accomplishments:
Improved territorial expansion and tile scoring
Corrected randomized resource production calculations
Implemented pointers within territory expansion
Added individual civilization identities / ownership
	Player & enemy civilizations
		Independent civilization stats, construction, & development
Next Steps: Expand enemy AI behavior, begin military / combat mechanics, and condense the screen between turns to fit in one page

12/6:
Overview: Improved the console interface to display both civilizations simultaneously while reducing the amount of info displayed between turns
Challenges: Condensing civilization stats without removing important information & fixed overlapping console output when advancing turns
Accomplishments:
Implemented side-by-side statistics
	Combined resource stats w/ storage capacity
	Combined population stats w/ housing capacity
Implemented condensed turn event messages
	Added detailed events option
	Added civilization map legend
Condensed menu options
Implemented console refresh between turns
Next Steps: Add military buildings & combat system (dice-based)

### Week 3

12/7:
Overview: Addressed feedback and corrected menu issue. Implemented try/catch input validation. And restructured Civilization class into smaller, independent systems
Challenges: Transferring existing code into separate classes while maintaining the working simulation. **WHILE TESTING** found that the AI loves building warehouses... that will need to be addressed later on
Accomplishments:
Corrected gameplay menu navigation
Implemented try/catch input validation
Created independent ResourceSystem class
Created independent ConstructionSystem class
	Reduced the Civilization class!!
Next Steps: Implement the military class, recruitment, and the dice-based combat

12/8:
Overview: Finished refactoring Civilization class by moving the resource system and construction system to their own files. Implemented Military class with construction, recruitment, and additional player control
Challenges: Integrating moved code back into game. Added military construction that replaces existing houses. Was difficult to get that to work properly
Accomplishments:
Created Military class
	Added military construction requirements & resource deduction
Added barracks construction that replaces existing houses
Added military stats & status to turn events section
Added player-controlled military construction
Next steps: Implement enemy military construction and start the combat system (finally!!)

12/9:
Overview: Completed military system by adding military construction for enemy civilization
Challenges: Establishing military construction priority (still in progress)
Accomplishments:
Added auto enemy military construction
	Population-based recruitment targets
		Reused military construction & recruitment functionality
Integrated enemy military decisions to turn progression
Next Steps: Dice-based combat & territorial conquest

12/10:
Overview: Continued development of military system by adding dice-based combat. Started foundation for military engagements & territorial conflict
Challenges: Determining how unequal military sizes work | How tied dice rolls work | How the heck I make a tie go one way or another | Adding casualties without screwing up civilian population | Establishing territorial border detection
Accomplishments:
Created Combat class
Added randomized 6-sided dice rolls
	Added dice sorting for roll comparison
Added defender advantage for tied rolls
Started territorial border detection
Next Steps: Added combat into gameplay menu, figure out auto enemy attacks, and figure out how to divide up territory after successful battles

12/11:
Overview: Completed the addition of military combat and territory conquest. Both civilizations can attack and capture enemy territory (when territories are bordering each other)
Challenges: Had a switch statement error when working on the new combat menu. When testing new combat, the two civilizations didn't border each other in larger maps, so I had to make attacking an option whenever military is available
Accomplishments:
Corrected territory border detection
Added military combat
	Player-initiated
	Autonomous for enemy
	Bordered territory transfers
	Engagement without shared border
Restricted civilizations to one attack per turn
Added territory conquest & building ownership transfers
Fixed the switch statement scope
Next Steps: Complete refactoring of Civilization class, continue to fix bugs found when testing, add victory / defeat conditions, and FINAL BALANCING!!

12/12:
Overview: Finished refactoring Civilization class by separating display & population management into their own systems
Challenges: Totally screwed up when refactoring (70 errors)
	Found duplicated code after the population transfer
Found some gameplay features that need to be fixed (no consequence for attack vs 0 military)
Accomplishments:
Corrected main menu start up delay that was caused by military testing
Refactored Civilization class
	Added CivilizationDisplay class
		Moved civilization stats | comparison format | turn events
	Added PopulationSystem class
		Moved growth | decline | housing | previous-turn stats
Updated military recruitment to communicate w/ new classes
REDUCED CIVILIZATION FROM ~570 LINES TO ~300
Next Steps: Add victory / defeat conditions, resource balance adjustments, & military construction balancing.
### Week 4

My final stand up...

12/14:
Overview: Implemented victory, defeat, and draw conditions to provide simulation with definitive ending. Expanded military combat to allow player to inflict civilian casualties against undefended enemy
Improvements: Integraded additional game states, civilization survival checks, and final game outcome screen (displays world, civilization stats, and final turn events)
Challenges: Darn compilation errors because I put new code in the wrong location... and missed a Boolean declaration in military attack function... short week jitters...
Accomplishments:
Implemented victory, defeat, and draw conditions
	Created dedicated game outcome screen
Integrated survival checks in turn progression
*Added temp outcome tests*
Next Steps: Implement food consumption based on civilian & military population, balance resource production & auto construction, and test the hell out of my game

12/15:
Overview: Expanded the civilizatoin survival system by implementing combined civilian & military food consumption, balancing food production, and improving starvation mechanics
Improvements: Reduced natural food production, adjusted farm production bonus, enabled earlier farm consturciton, and implemented conssitent population decline during food shortages
Challenges: Found a missing game state transition, and while testing found that enemy couldn't affect payer population
Accomplishments:
Implemented combined civilian & military food consumption
Balanced natural food gathering & farm production
Implemented starvation-based population decline
Added earlier autonomous farm construction
Next Steps: Improve autonomous construction priorities, address more imbalances, and finalize gameplay presentation

12/16:
Overview: Improved autonomous civilization development. Introduced player intervention. Refined military combat
Challenges: Adding player control over civilian construction priorities
Accomplishments:
Improved autonomous construction priorities
	Implemented population-based building requirements
	Restricted unnecessary warehouse construction
Refactored construction initiation into reusable function
Added ability to replace or cancel construction requests
Expanded map legend to identify civilian buildings
Updated gameplay menu
Next Steps: Final gameplay & balancing tests and submission

12/17:
Overview: Completed the final gameplay demonstration, Milestone 4 documentation, and gameplay screenshots
Challenges: Balancing the different simulation systems
Accomplishments:
Completed the final playable simulation
Completed Milestone 4 documentation
Recorded the final code and gameplay demonstration
Captured final gameplay screenshots
Next Steps: Continue improving Age of Civilization