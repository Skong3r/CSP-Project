#include <SFML/Graphics.hpp>
// We import the SFML library. We use the graphics tools from this library.
// Without this we can't get a physical window that shows our robot moving.
#include <cmath>
// Imported the cmath library. We use this for mathematical operations like cos(), sin() and abs().
#include <vector>
// Imported the vector library to allow us the use of vectors.
// Vectors are like lists but elements can be added to them allowing them to grow.
#include <random>
// Imported the random library. This is used to randomize the run of the robot each time.
using namespace std;
// So that we don't have to write std:: each time.
struct wall { // We create a new data type called wall. This is similar to how classes work in python.
    float cx, cy, w, h;
    // each variable that will be initialized to datatype "wall" will have a center x (cx), center y (cy) [coordinates],
    // width, and height. The cx and cy give us coordinates and the width and height allow us to create that wall to
    // scale.
    sf::Color color;
    // To differentiate between different structures in the room, we give each wall a different color.
    // For Example: the Grey colored wall represents a TV stand that will be discovered by the robot.
}; // We close the structure/datatype here.
/// So a wall takes five values, the color, two for the size, and two for its coordinates. Making this a separate
/// datatype reduces the need for us to create multiple variables for each different wall and link all of them together.
/// This allows us to keep track of the position and how much space each wall takes in our output (along with color).
/// This is necessary later as the robot must collide with these walls and reveal them. If the walls position is not
/// known beforehand, we cannot know if the moving robot has touched/reached the wall to reveal it.
bool collision_check(float x, float y, float r, const wall &w) { // Now we use a function called collision_check.
    // This function is used to check if the robot is touching the wall. It takes four arguments. x (float datatype) is
    // the x coordinate of the robot. y (float datatype) is the y coordinate of the robot. r is the radius of the robot
    // (robot is represented by a circle). Finally, &w (wall structure/datatype) takes all the walls information.
    // The walls information is take using & to take the exact information from same memory address, furthermore, const
    // is used to ensure this information is not changed (This information includes; position, color, size, as available
    // in the wall structure. The function returns a boolean value; True if the robot is touching the wall and False if
    // it is not.
    return abs(x - w.cx) < (w.w/2 + r) && abs(y - w.cy) < (w.h/2 + r);
    // abs(x-w.cx); this gives us how far the robot (x coordinate of the robot) is from the center of the wall (center
    // x coordinate of the wall. abs gives us the answer in positive (absolute value). (w.w/2 + r); this is the maximum
    // distance at which the robot can be touching the wall (walls width divided by 2 + the robots radius). If the robot
    // is closer to the wall than this (as the sign "<" checks) then we conclude that the robot has collided with the
    // wall. Similarly, we use this same check for the y coordinates of the robot and wall. We use an and statement
    // because collision would only happen if the robot is close in both x and y directions. For example, if robot is
    // only close in the x direction, then it may be out of bounds from the y direction, thus it is not overlapping
    // with the wall.
} // We close the function here.
sf::Vector2f screen_coords(float x, float y, int size=800) { // Another function. The only other function (except for
    // the main one. This one is called screen_coords. As the name suggests, it is used to convert our mathematical
    // coords to coords that are available on screen. For our screen coordinates, they start at (0,0) from the top left
    // and go to (800,800) at the bottom right [x positive goes towards right, y positive goes towards the bottom].
    // Basically, this means that we have a 800 pixel screen. So we use size as 800. x and y arguments are mathematical
    // coordinates inputted to the function. The function returns a vector in (X,Y) where the X and Y are coordinates
    // on our screen which is displayed through SFML. In simpler terms, the function takes the size of a grid along
    // with coordinates on that grid and changes the scale.
    float scale = size / 10.0f;
    // Our mathematical coords go from - 5.0 to + 5.0, so the total area is 10.0. To calculate the scale we multiply the
    // mathematical coords by, we divide the number of screen pixels by this value. We then multiply the found scale to
    // the mathematical x and y coords. 800/10.0 = 80. So 1 unit in mathematical coords represents around 93
    // pixels on screen.
    return {(x + 5.0f) * scale, (5.0f - y) * scale};
    // In our mathematical coordinates, (0,0) is the center. But in screen coordinates, (0,0) is the top left.
    // Therefore, we have to shift our coords before multiplying them with the scale. For the x coord, we add 5.0
    // because the left edge in mathematical coordinates is -5.0. For the y coord, we subtract it from 5.0 instead.
    // This is because in mathematical representation, -5.0 is towards the bottom (and adding to this number moves the
    // coordinate upward [y is positive in upward direction]). But on screen y is positive in downward direction. So,
    // subtracting the coord from 5.0 gives us an accurate value. For example math coord (-5.0, -5.0) [in the bottom
    // left] is converted to screen coord (0, 800) [in the bottom left again]. Similarly, (5.0, 5.0) is converted to
    // (800, 0) in the top right.
} // We close the function here.
int main() { // Now we use our main function.
    sf::RenderWindow window(sf::VideoMode(800, 800), "2D Mapping");
    // This creates the window that shows our robot discovering the walls. It renders the window/screen on which the
    // room is displayed. Video mode is used to create a video showing the robot moving, rather than a single image.
    window.setFramerateLimit(60);
    // We set a frame limit of 60 frames per second. We can increase or decrease this if required.
    sf::Color outer_walls_color(150, 150, 150);
    // We set the color of the outer walls of the room to light grey.
    sf::Color path_color(255, 100, 100, 150);
    // We set the color of the path left behind by the robot to red. The alpha represents transparency, indicating that
    // the red color of the path is slightly transparent. The red path on the screen is the path left behind by the
    // robot, i.e: the path the robot has travelled.
    sf::Color bed_color(139, 69, 19);
    // We set the color of the bed in the room to brown.
    sf::Color sofa_color(0, 212, 255);
    // // We set the color of the sofa to cyan.
    sf::Color cupboard_color(255, 165, 0);
    // // We set the color of the cupboard to orange.
    sf::Color tv_color(255, 0, 255);
    // We set the color of the tv stand to pink.
    sf::Color table_color(0, 255, 0);
    // We set the color of the table stand to green.
    vector<wall> maze = { // We now create a vector/list of walls, The walls in this list are all that the robot has to
        // discover. They include the outer walls of the room, the tv stand, the sofa, the table, and the bed.
        {-4.5, 0, 0.5, 10, outer_walls_color}, {4.5, 0, 0.5, 10, outer_walls_color},
        {0, 4.5, 10, 0.5, outer_walls_color}, {0, -4.5, 10, 0.5, outer_walls_color},
        // These four walls are the OUTER WALLS of the room. Again, the cx and cy of each wall is the center x and y
        // coordinate, w is the width of the wall, and h is the height. This is all according to the previously defined
        // wall structure/datatype. All other walls beneath take the same inputs.
        {-3.0, 2.5, 2.0, 2.5, bed_color},
        // This represents the bed in the room. We give it the color "bed_color" which was defined previously.
        // The coordinates (-3.0, 2.5) as the center with a width of 2 and height of 2.5 show that the bed is in the
        // top left of the room [-x and +y center].
        {2.5, 3.5, 3.0, 0.5, cupboard_color},
        // This represents the cupboard in the room. We give it the color "cupboard_color" which was defined previously.
        // The coordinates (2.5, 3.5) as the center with a width of 3.0 and height of 0.5 show that the cupboard is in
        // the top right of the room [+x and +y center].
        {2.5, -1.5, 1.0, 3.5, sofa_color},
        // This represents the sofa in the room. We give it the color "sofa_color" which was defined previously.
        // The coordinates (2.5, -1.5) as the center with a width of 1 and height of 3.5 show that the sofa is in
        // the bottom right of the room [+x and -y center].
        {0.0, -0.5, 1.0, 1.0, table_color},
        // This represents the table in the room. We give it the color "table_color" which was defined previously.
        // The coordinates (0.0, -0.5) as the center with a width of 1 and height of 1 show that the table is near
        // the center of the room [as cx is 0 and cy is close to 0 (-0.5)]. Furthermore, the table is square in shape
        // because the width is equal to height.
        {-2.0, -2.5, 1.5, 0.5, tv_color}
        // This represents the tv stand in the room. We give it the color "tv_color" which was defined previously.
        // The coordinates (-2.0, -2.5) as the center with a width of 1.5 and height of 0.5 show that the tv stand is
        // in the bottom left of the room [-x and -y center].
    }; // We close the vector labeled "maze" here.
    float robots_x = 0.0f, robots_y = 2.0f, theta = 0.7f; // Starting position of the robot (x and y coords) + the
    // angle by which the robot rotates when it hits a wall the first time. The first time the robot changes direction
    // by an angle of 0.7f. After this we randomize the change so that the robot travels in different directions.
    // Randomization ensures that the robot will go to every single place on the screen eventually. If the change in
    // direction were set to a value, then the robot may get stuck in a path on loop.
    float v = 0.05f; // We set the speed of the robot here. Larger speeds may break the program because the robot may
    // travel through a wall before the collision is detected.
    float r = 0.12f; // The radius of the robot. The robot is represented by a white circle.
    vector<sf::Vector2f> path; // sf::Vector2f; Vector2 means a 2D point (x and y coords),f represents floating point
    // numbers, and sf is from our SFML graphics library. Together, this represents a point on the screen with x and y
    // coords. Overall we create a vector/list of 2-dimensional coordinates. The coordinates we will use for this will
    // be the path of the robot. This vector stores the path the robot has travelled. We store this to show the path of
    // the robot later.
    vector<vector<sf::Vector2f>> discovered(maze.size()); // Again we use a vector/list of 2D points. But this time
    // we use a "nested" list/vector. Or in other words, a list of lists of points (like a 2D array). maze.size
    // represents the number of walls. For each wall, we store every point that the robot has collided to. So overall,
    // we get one list for each wall, the list contains all points where the robot has collided with said wall. This
    // list is later used to show/draw where the robot touched the wall, i.e: make the wall appear when touched.
    static random_device rd; // Uses hardware to generate a random seed
    static mt19937 gen(rd()); // Uses the random seed generated to generate random numbers. mt19937 is the mersene
    // twister and it is better for use than rand() because rand() is still predictible to an extent and may have
    // repeating patterns. For an analogy, rand() is like flipping a coin, while mt19937 is like a physics based
    // randomizer.
    uniform_real_distribution<float> noise(-0.05f, 0.05f); // Gives us random floating point numbers between -0.05
    // and 0.05. These numbers are used to create randomness in the robots movement as they are later added to the
    // theta variable.
    while(window.isOpen()) { // This loop runs the program until the user closes the display window.
        sf::Event event; // sf:Event is a special SFML datatype. It is used here to store any actions performed on the
        // display window. For example: If the user hits the close button on the window, the action is stored in the
        // variable "event" using the while loop below.
        while(window.pollEvent(event)) { // The statement window.pollEvent(event) is used to check if anything
            // happened in the window. If something happened; like the user clicked a button or the user closed the
            // window, then the action is stored in the "event" variable. If nothing happened then it returns False.
            // The while loop runs until False is returned. This way any and all events are checked one by one.
            if(event.type == sf::Event::Closed) { // Checks if the "event" variable is closed. The event.type could
                // have been KeyPressed, MouseMoved, etc. This basically, checks if the user closed the display window,
                // i.e: if the event.type is Closed.
                window.close(); // Closes the display window if the "if" statement is true.
            } // End of "if" statement.
        } // End of while loop.
        for(int s=0; s<5; s++) { // Our program is currently set to render 60 frames per second. This loop controls how
            // much the robot moves in each individual frame. Currently, we have set it to loop 5 times, which means
            // that the robot makes 5 movements in each frame. We do 5 because 1 movement per frame is too slow while
            // 10 would be too fast.
            float next_x = robots_x + v * cos(theta); // This is a formula used to find the next x coordinate/position
            // of the robot. We take the robots initial x coordinate and add the speed multiplied by cos(theta) [for
            // horizontal movement, like in dynamics free body diagrams] to get the next x coordinate where the robot
            // will end up on at the end of this movement.
            float next_y = robots_y + v * sin(theta); // This is a formula used to find the next y coordinate/position
            // of the robot. Similar to x coordinate, we take the robots initial y coordinate and add the speed
            // multiplied by sin(theta) [for vertical movement] to get the next y coordinate where the robot will end
            // up on at the end of this movement.
            bool hit = false; // We initialize a variable labeled "hit" as False. This variable is of boolean datatype
            // and used to determine if the robot has collided with anything. When the robot hits anything this variable
            // changes to True. We use this to determine if the robot can continue travelling in the direction that the
            // next_x and next_y we calculated indicate. Simply, we check if the next_x and next_y are out of bounds of
            // any walls we defined earlier. If they are out of bounds, then this variable remains False and the robot
            // can proceed to the next_x and next_y calculated. If they are not out of bounds, then we calculate a new
            // next_x and next_y while highlighting the point where the robot contacted a wall to show that it was
            // "discovered".
            for(int i=0; i<maze.size(); i++) { // maze.size() is the length/size of the vector "maze". We use this loop
                // to go through all our walls in the vector "maze" one by one.
                if(collision_check(next_x, next_y, r, maze[i])) { // Now we call the function "collision_check" which we
                    // defined earlier. We use an if statement that runs if a collision between the robot and the
                    // current wall is detected. If a collision is not detected (function returns "False") then the for
                    // loop moves on to the next wall and again checks for collisions. This happens until all walls are
                    // checked or a collision is detected.
                    discovered[i].push_back(screen_coords(next_x, next_y)); // Since a collision was detected (if
                    // statement is True) we update our vector "discovered". We use discovered[i] to update the point
                    // for wall "i" (using loop). We also use the other function we defined previously here. The
                    // function "screen_coords) converts the next_x and next_y coords from our mathematical coordinates
                    // to on-screen coordinates. next_x and next_y are converted because this is the position the robot
                    // would travel to where it would collide with the wall. push_back adds these converted coordinates
                    // into the vector "discovered". This allows us to store the coordinates of all points the robot
                    // collides with so that we can highlight those points later.
                    float dx = next_x - maze[i].cx; // dx represents distance in x direction from the walls center to
                    // the robot. next_x is x coordinate of robot and maze[i].cx gives us x coordinate of the walls
                    // center.
                    float dy = next_y - maze[i].cy; // dy represents distance in y direction from the walls center to
                    // the robot. next_y is y coordinate of robot and maze[i].cy gives us y coordinate of the walls
                    // center.
                    /// We use both dx and dy in the if statement below.
                    if (abs(dx / (maze[i].w/2+r)) > abs(dy / (maze[i].h/2+r))) { // We use this if statement to
                        // properly calculate a new value for theta. (maze[i].w/2 + r) is like (w.w/2 +r) which we used
                        // previously in our "collision_check" function. It is the same as before, in that it gives the
                        // maximum allowable distance the robot can be from the wall in the horizontal direction without
                        // touching the wall. Similarly, (maze[i].h/2 + r) is the maximum allowable distance the robot
                        // can be from the wall in the vertical direction without touching the wall. We divide dx and dy
                        // with these respectively to find their respective ratios. These ratios allow us to determine
                        // if the collision occurred in the left/right side of the wall [if dx ratio > dy ratio, i.e: if
                        // statement is True] or if the collision occurred in the top/bottom side of the wall [if
                        // dx ratio < dy ratio, i.e: if statement is False]. We use this to calculate our value of theta
                        // accordingly. For example; theta cannot be set to (pi - theta) [horizontal bounce] if the
                        // robot hit the top or bottom of the wall as this would not result in a proper bounce off of
                        // the wall.
                        theta = 3.14159f - theta; // We set theta to (pi - theta), only if the "if" statement is True.
                        // This new value of theta allows us to show a horizontal bounce in case the robot hits the
                        // right/left side of the wall.
                    } // We end the "if" statement here.
                    else { // We use an "else" statement here to set a different value of theta when the "if" statement
                        // is False.
                        theta = -theta; // We set theta to (-theta), only if the "if" statement is False.
                        // This new value of theta allows us to show a vertical bounce in case the robot hits the
                        // top/bottom side of the wall.
                    } // We end the else statement here.
                    theta += noise(gen); // We add the randomizer (-0.05 to 0.05) to the new value of theta so that
                    // the robots movements are randomized. We randomize the movement of the robot so that it never gets
                    // stuck in a loop and discovers all parts of the map given enough time.
                    hit = true; // We set the variable "hit" to true because a collision has occurred. We use this later
                    // in the if statement outside this loop.
                    break; // We break this loop here because a collision has happened. This is done so that we only
                    // have to deal with one collision at a time. So we break the loop for checking collisions after a
                    // collision is discovered. Outside this loop we calculate new next_x and next_y values using the
                    // value of theta we updated inside this loop.
                } // We end the if statement that checks collisions between robot and wall here.
            } // We end the loop which goes through all walls for the if statement to check collision with here.
            if(!hit) { // We now use a new "if" statement after the previous loop. The previous loop has determined
                // whether or not the robot collided with anything. We now check the "hit" variable which would update
                // in case of a collision. If the "hit" variable has not updated (remains False) then this statement
                // runs.
                robots_x = next_x; // We update the x coordinate of the robot to next_x.
                robots_y = next_y; // We update the y coordinate of the robot to next_y.
                /// We now update the robots x and y coordinates after we confirm that these updated coordinates do not
                /// overlap with any walls
            } // We end the "if" statement here.
            /// The four if statements below were added afterwards when we encountered a new problem.
            /// The problem: On some runs, the robot would "get stuck" in the corners of the outer walls. This would
            /// cause repeated collisions with those walls and the robot would thus "no-clip" out of the outer walls
            /// and exit the screen. To fix this problem, we constantly check (in each loop) whether or not the robot
            /// is still within the range of the outer walls using these four "if" statements.
            if (robots_x > 4.5f) { // Whenever our robots x coordinate exceeds 4.5, we reset it to 4.5 and calculate a
                // new value for theta to bring/teleport the robot back to the position it was in before it accidentally
                // left the map. (4.5 is used for all of these because our mathematical coordinates go from -5.0 to 5.0.
                // We add the width/height of the outer walls to this to find maximum coordinates robot can go to,
                // which is from -4.5 to 4.5.
                robots_x = 4.5f; // We reset the robots x coordinate.
                theta = 3.14159f - theta; // We calculate a new value for theta (similar to horizontal bounce
                // calculation because we are dealing with x coordinate).
            } // We close this "if" statement here.
            if (robots_x < -4.5f) { // Whenever our robots x coordinate goes below 4.5, we reset it to -4.5 and
                // calculate a new value for theta to bring/teleport the robot back to the position it was in before
                // it accidentally left the map.
                robots_x = -4.5f; // We reset the robots x coordinate.
                theta = 3.14159f - theta; // We calculate a new value for theta (similar to horizontal bounce
                // calculation because we are dealing with x coordinate).
            } // We close this "if" statement here.
            if (robots_y > 4.5f) { // Whenever our robots y coordinate exceeds 4.5, we reset it to 4.5 and calculate a
                // new value for theta to bring/teleport the robot back to the position it was in before it accidentally
                // left the map.
                robots_y = 4.5f; // We reset the robots y coordinate.
                theta = -theta; // We calculate a new value for theta (similar to vertical bounce calculation
                // because we are dealing with y coordinate).
            } // We close this "if" statement here.
            if (robots_y < -4.5f) { // Whenever our robots y coordinate goes below 4.5, we reset it to -4.5 and
                // calculate a new value for theta to bring/teleport the robot back to the position it was in before it
                // accidentally left the map.
                robots_y = -4.5f; // We reset the robots y coordinate.
                theta = -theta; // We calculate a new value for theta (similar to vertical bounce calculation
                // because we are dealing with y coordinate).
            } // We close this "if" statement here.
            path.push_back(screen_coords(robots_x, robots_y)); // We update the path of the robot by storing the new
            // coordinates it has travelled to in this 2D vector (similar to how we updated the vector "discovered".
            // Again, we use push_back to add the coordinates (which are first converted by screen_coords) to the
            // vector "path".
        } // We close the "for" loop, which does 5 movements of the robot per frame, here.
        /// Now we have done all the calculations we need. So we start "drawing" our robot, its path, and discovered
        /// walls.
        window.clear(sf::Color(20, 20, 30));
        // We start with this command to clear all previously made "drawings". The background color is set accordingly.
        for(int i=0; i<maze.size(); i++) { // We use another loop that goes through all the walls. maze.size is the
            // number of walls we have. This loops purpose is to plot/draw all the discovered points.
            for(auto &p : discovered[i]) { // This is a range-based loop that goes through every element
                // "p" inside the "discovered" vector. We use &p to use original value rather than a duplicate as this
                // is more efficient (doesn't require more memory for duplicate variable). p represents a 2D coordinate
                // with p.x and p.y. We basically go through each coordinate stored in the "discovered" vector and
                // draw/plot a dot at that coordinate. "auto" is used so that the compiler figures out the type itself
                // without need for specification.
                sf::CircleShape c(2); // Creates a circle of radius 2 pixels (A dot to show discovered point).
                c.setFillColor(maze[i].color); // Sets the color of the dot. The color is taken from the vector "maze"
                // based on which wall we are colliding with. For example; brown for bed, cyan for sofa, etc.
                c.setPosition(p); // We have created a circle already, we now place that circle at point p on our
                // screen. p is already in screen coordinates (not mathematical) because we converted the values before
                // adding them to "discovered" vector.
                window.draw(c); // Draws the circle onto the window.
            } // Closes the internal for loop, so we move on to the next wall.
        } // Ends the outer loop once all points for each wall have been drawn.
        if (path.size() > 1) {
            // We check if the "path" vector has more than one point. We do this because we need at
            // least two points to draw a line.
            sf::VertexArray lines(sf::PrimitiveType::LineStrip, path.size()); // Linestrip is used to create
            // a connected line. Point 1 connected to Point 2 connected to Point 3. We create a VertexArray called
            // "lines" here, which is used to store connected vertices. This is a special SFML structure used for
            // drawing different shapes.
            for (size_t i = 0; i < path.size(); ++i) { // Used to loop through all points stored in the "path" vector.
                lines[i].position = path[i]; // We assign each point from the path vector to a vertex in "lines". This
                // is used to connect them in a continuous line through SFML.
                lines[i].color = path_color; // Sets the color of the path as defined previously, to transparent red.
            } // We end the loop here after all coordinates in "path" vector have been assigned to a vertex in
            // the "lines" VertexArray.
            window.draw(lines); // We use this command to draw the entire path as a single connected shape onto
            // the window.
        } // End of "if" statement since current available path is drawn.
        sf::CircleShape robot(8); // Used to draw the robot itself. Robot is represented by a circle of radius
        // 8 pixels.
        robot.setFillColor(sf::Color::White); // Sets color of the robot to white.
        robot.setOrigin(8, 8); // Sets the origin/reference point of the robot to (8,8).
        robot.setPosition(screen_coords(robots_x, robots_y)); // Converts the math coords to screen coords and sets the
        // robot at the position on screen.
        window.draw(robot); // Draws the robot.
        window.display(); // Like plt.show() in matplotlib, this is used at the end to show everything we drew on the
            // window
    } // End of while loop which runs while the screen is open and no "Event" occurs to disrupt it [Closing the window].
    return 0; // return value for main function.
} // End of main function.
