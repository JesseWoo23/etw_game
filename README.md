# team04

Escape the Wizard, by JUMP.KT

Members:
- Jesse Woo (39616545)
- Kotaro Ito (97979371)
- Michael Leung (86024908)
- Tyler Nie (39104732)
- Preston San (66990490)
- Umair Nafee (41130212)

### Game Description:

Escape the Wizard is a vertically scrolling platformer where the player, an ex-prisoner of the wizard, ascends the tower in a perilous climb. The escapee must solve puzzles, make use of monsters, and avoid hazardous terrain, all while fleeing from their fellow escapees who happen to be ravenous beasts ready to eat everything in their path. 

### User inputs
 - A: player moves left, or wall slide if against a left wall
 - D: player moves right, or wall slide if against a right wall
 - Space: player jumps, or wall jumps if wall sliding
 - R: player uses held item
 - F: player enters door
 - ;: toggle fps counter
 - M: mute music
 - Esc: pause the game, or unpause if paused
	- R (while paused): restart level
	- Q (while paused): quit game


## Proposal

[Link](/doc/proposal.pdf)

## Milestone 3

### Screenshots

![Image](/doc/start-1.png)
Here, the start screen shows on game launch.

![Image](/doc/test-10.png)
Here, the player is sliding against a wall, producing particles. Beneath them, the only the tutorial text relevant to the current part of the tutorial is shown.

![Image](/doc/test-4.png)
Here, the items of fireball (purple, lower) and jumper (red, higher) are shown. The slime is also shown in its pen climbing a side wall.

![Image](/doc/test-6.png)
Here, the player has picked up fireball and turned purple to show that, they have fired a fireball which is leaving behind a trail of particles.

![Image](/doc/test-5.png)
Here, the player has fired a fireball at the crab, stunning it as the fireball bursts into particles.

![Image](/doc/test-8.png)
Here, the player has picked up jumper, and turned red to show that.

![Image](/doc/test-9.png)
Here, the player has used jumper, returning to their regular colour and gaining a vertical boost. The particle cloud below drifts around their original location.

![Image](/doc/tutorial-hall-1.png)
Here, the player has entered the first tutorial hallway, showing off mechanics in a safe location.

![Image](/doc/grade-1.png)
Here, the player has received a grade of A, resulting in rainbow shifting text and fireworks.

### Required Elements
 - Playability: 5 minutes of gameplay with tutorial, tutorial hallways, and three levels, each showing off new mechanics or gameplay 
	- Level 2 (new): Button-gates, golems, emphasis on puzzle-solving
	- Level 3 (new): Bats, jumper item, emphasis on vertical platforming
 - Robustness, Memory Management: Limited life entities deleted properly as needed (particles, projectiles, items)
 - Robustness, User Input: User inputs processed accordingly, unknown user inputs do not cause any errors or crashes
 - Robustness, Realtime Performance: Inefficient code avoided where possible, segmented tutorial for less draw calls, and instanced rendering for particles work to make sure game runs smoothly
 - Stability: Game does not have any known game-crashing bugs, quitting supported through pause menu, game resolution is fixed across different machines
 - Test Plan: See [file](/doc/M3-Test-Plan.pdf) in /doc/. for new systems and elements. Prior test plans from prior milestones show previous additions and actions.
 - Bugs: See github for list of bugs (as of now, all closed)

### Creative Elements
 - Basic Integrated Assets:
	- Largely implemented in Milestone 2, but continued on in Milestone 3. All on-screen entities has a texture, except for special case of particles
	- Assets created by team members through art creation tools
 - Simple Rendering Effects:
	- Colour uniform used to help show player state
	- Death animation has over time shift, held item changes player colour
	- Basic directionality for sprites based on scale passed into transform uniform
	- Crabs, Golems, Peashooter, and Player
	- Colour uniform used to give grade text rainbow shift effect when player achieves grade A on a level
 - Particle system:
	- Particle system implemented with particles and particle emitters with customizable attributes given at creation. Particles are rendered with instanced rendering, where the list of particle structs is put into VBO with appropriate divisors to show the size, colour, and position for each individual particle to be used in a single draw call.
	- Particles used in wall sliding, projectiles, grade A fireworks, and more.

## Credits:
 - Credit DRAGON-STUDIO on pixabat for Fireworks 08 sound effect

## Milestone 2

### Screenshots

![Image](/doc/tutorial-1.png)
Here, the player is in the tutorial room showing how movement works, and that crabs are safe directly on top of them, which may not be apparent. Coins and doors are also introduced.

![Image](/doc/level-1.png)
Here, the rising danger tide has made the lower part of the level inaccesible. The player has collected some coins, which is reflected in the score in the bottom-left.

![Image](/doc/level-2.png)
Here, the player has taken damage from touching the side of a crab, and is flashing white before respawning.

![Image](/doc/level-4.png)
Here, the player takes the door to the hallway, escaping the rising danger tide.

![Image](/doc/hallway-1.png)
Here, the player recieves a grade for their percentage of coins collected from the previous level.

![Image](/doc/test-1.png)
Here, the player has gone into the eyesight of an aggro crab who changed directions to face them.=,

![Image](/doc/test-2.png)
Here, the player has taken the rocket platform to go up and get a vertical boost. To the left is the bat following its flight curve and the golem which is static.

![Image](/doc/test-3.png)
Here, the player is stepping on the button to open the gate, and has awoken the golem by standing in its vision. It is walking towards the player.

### Required Elements
 - Game AI: Decision tree AI struct made and added for the AggroCrab, Crab, and the Golem. Crab bounces against walls. The AggroCrab will move left and right to patrol their platform and upon seeing a player, it will immediately move towards them. The golem will remain static while unable to see the player, but move towards the player upon detection. 
 - Animation & Assets: Assets are added as .png files. Animations are done by cycling through the given assets for each entity based on the entity’s state and the parameters given at creation (frames, timing between frames, etc.). For example, there is a walk cycle for the player that plays while the player is running, changing scale.y based on the player's direction.
 - Mesh-based Collision Detection & Resolution: The crabs and bats have mesh-based collision. Both entities have concave meshes and collide with the bounding box of the player/box of terrain etc. The top of the heads of both entities are safe for the players to land/walk on, but the sides (claws of the crab and wings of the bat) will kill the player if they move too far laterally.
 - Help: The player starts in the basic tutorial for movement, controls, coins, and crabs. Other features are discovered through play.
 - FPS counter: The FPS counter is added in the top left, toggleable via semicolon (;).
 - Playability: The game is now equipped with a tutorial room, one level and a scoring chamber. There is also a test room for players to test the features we are currently adding in for next levels like the golem, bat, button-gate, and rocket platform. When playing through all of these (at a reasonable non-optimized pace) the gameplay will be more than 2 minutes long.
 - Stability: The game runs at a stable FPS (~60 on laptop, 100+ on PC) and has not encountered any game-crashing or freezing bugs in our testing.
 - Reporting: See [file](/doc/M2-Test-Plan.pdf) in /doc/. for test plan. Ongoing bugs:
	- P2 - Certain death positions result in clipping through walls
	- P3 - Standing on a moving door sometimes bugged

### Creative Elements
 - Complex prescribed motion
	- Coin animation: Implemented a smooth bobbing motion using Hermite interpolation to create a natural up-down with ease-in/ease-out pacing.
	- Bat: The bat is created with A (endpoint), B (endpoint), and C (midpoint) to form a Bezier curve. Its velocity vector is updated using the tangent of this curve at its current position for a smooth, curved path.
 - Audio feedback
	- There are two separate tracks (calm and level) that play during their assigned stages using the SDL2_mixer library. Sound effects for the coin collection, minor death, major death, door open, key collection, jumping, and gate opening are also played with use of this library.
	- Credit to DJARTMUSIC for “The Return Of The 8-Bit Era”
		- https://pixabay.com/music/video-games-the-return-of-the-8-bit-era-301292/
	- Credit to Chris Collins, indiemusicbox.com for “Chiptune Fantasy”
		- https://indiemusicbox.com/downloads/chiptune-fantasy/
	- Sound effects were custom-made using Bfxr
		- https://github.com/increpare/bfxr2


## Milestone 1

### Screenshot

![Image](/doc/screencap.png)

Here, the player (fish as a placeholder) has progressed through this mini-level and is jumping to the next platform. 
They have avoided the enemy which can send them back to the start, and are trying to get the key at the top left to open the gate in the bottom right.

### Required Elements

 - Textured Geometry: Player is rendered with a fish sprite, and pause icon rendered upon pausing.
 - Basic 2D Transformations: Moving entities use translation to move across the screen as per their velocity, all visible objects are scaled with value given at creation.
 - Key-frame / state interpolation: Color changing damage animation makes use of LERP to shift red then black. Camera uses quadratic interpolation for smooth zoom in/out on death animation.
 - Keyboard / mouse control: Player can be controlled with A, D, and space to move around.
 - Random / coded action: Enemy crab walks left and right, turning when hitting a wall or a ledge. 
 - Well-defined game-space boundaries: Terrain prevents player from escaping boundaries, but if they do then player is respawned as if taken damage.
 - Simple collision detection & resolution (e.g. between square sprites): All entities with InSpace component uses AABB collision detection with each other based on their position and scale.
 - Stable frame rate and minimal game lag: No noticeable lag when run on our machines, memory useage around 124 MB.
 - All README sections and sub-sections above are completed as described: See doc.
 - Test plan that covers game play and excepted outcomes: See [file](/doc/test-plan.pdf) in /doc/.
 - Using GitHub Issues, record any bugs: Github issues opened as needed and closed when resolved. See git repo for history.


### Creative Elements

- Basic Physics (basic): Gravity is implemented as acceleration downwards, taking effect when a moving entity is in the air. Same gravity constant is used for all affected entites (note: low-ish gravity is on purpose for game feel). Player movement is based on acceleration when A or D is pressed, and slows down to an eventual stop when the pressed key is released.
- Camera Controls (basic): The camera was implemented by adding a camera entity to the world containing the camera component. On world init, the camera is created, and every frame, the camera's y-value is set to the player's y-value, with the x-value being fixed as we don't want any horizontal camera movement. On death and respawn, a small zoom effect is triggered. The zoom is eased out quadratically such that it begins quickly and ends slowly. To render the camera, we use the projection matrix to return the camera's position, modified by its zoom value.