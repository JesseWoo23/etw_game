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
 - J: player uses held item (items and usage of them not implemented yet)
 - Esc: pause the game, or unpause if paused


## Proposal

[Link](/doc/proposal.pdf)

## Milestone 1

### Screenshot

![Image](/doc/EtW-screencap.png)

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