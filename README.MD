501313741
Matthew Bowman
Assignment 2 - CPS511

## SETUP
Run and debug using "Run Raylib Program" through vscode, or compile and run the main.exe executable.
If it makes it easier, you can pull the entire repository by cloning from this link: https://github.com/Matt87B/drone-package-delivery
The .vscode config files make building and running this project much easier so I highly recommend cloning the repository rather than manually setting it up yourself. 

# KNOWN LIMITATIONS
I have a decal fragment shader, but it currently doesn't display anything but a black box on the drone. (I still managed to map the texture to the correct spot though)
I ran out of time and wasn't able to implement the laser scanner. (The red and green highlight are animated though)
Packages aren't specific to each house. I also didn't have enough time to implement any actual grabber model, so the package looks like it's floating when grabbed by the drone.
Despite these limitations, I am very proud of how it turned out and was able to implement some of the bonus features.

# WORKSPACE
I have separated different portions of the code into seperate files. mesh_utils.cpp holds all the mesh related helper functions (Normal generation, indices, etc. ). I've also added a portion to mesh_utils.cpp that automatically fills a mesh with invalid UV texture coordinates. 
I have implemented some new classes for game objects and to implement the required functionality (game_object.cpp, collision_manager.cpp, delivery_system.cpp, etc.)
I tried to make the drone feel as "real" as possible, giving it proper flight physics and using vector math with acceleration, velocity and gravity for position the drone. I've also
implemented proper collision logic for package-drone collision, package-house, package-ground collision as well as drone-everything-else collision. 

The game's Draw loop has been moved to a Draw3D function on line 184. Furthermore, each portion of the initialization process has been moved from main() and separated into their own individual functions within main.cpp
The orthographic camera is position below the drone, and also displays text when prompting the player to grab or drop the package. The packages each get checkered textures and the tarmac is subdivided and textured through it's own vertex and fragment shader. 

Finally, I implemented extra features like collision bounce, an altimeter, ground friction, rotor mix and dynamic propeller speed changes. 

# CONTROLS
The controls are the same as specified in the rubric. All motion is frame-rate dependant using GetFrameTime().

W A S D - Basic front back side to side movement relative to the drone's current facing direction
R F - Ascend and Descend
Q E - Rotate the drone (Yaw)
G - Auto grab a package (Package must be highlighted RED)
V - Drop a package (Can't be regrabbed after delivering to a house)
SPACEBAR - Start and Stop propellers
HOME - Reset everything back to start position (Drone, propellers, camera)
