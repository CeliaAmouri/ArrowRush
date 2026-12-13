##I added the demo video to the docs :)

# ArrowRush

# Project concept

ARROW CHALLENGE is a physical joystick game for players who want to
test their speed and accuracy. The player selects one of four profiles
and moves the joystick to match arrows shown by the machine.

There are two planned modes: Free Play, where the player builds a
streak at a consistent difficulty, and Challenger, a 75-second game in which the response time becomes
shorter as the game progresses. The game records correct answers, wrong answers, and missed arrows.

The dashboard displays
player statistics, a leaderboard and game history. An ultrasonic
sensor detects nearby players, while an LDR measures room light.

# Project tier

Target: Tier 2




# Live Stats


Correct, wrong, and missed arrows: updated during Challenger
mode so the player can follow their performance as they play.

Accuracy: the percentage of arrows answered correctly. It helps
players understand how accurate they were, rather than looking only at the number of correct answers.

Recent average accuracy: the  average over each player's latest five Challenger games. It helps players compare their recent performance with other players.

Challenger personal best: the player's highest accuracy and the date it was achieved. This gives players a record to try to beat.

Games below an accuracy target:shows how many lifetime games fell below a target selected on the dashboard.

Free Style personal best: the highest number of arrows a player answered correctly in one game. This is used for the Free Style leaderboard.

# How to run

## Libraries and nodes

- Arduino library: LiquidCrystal
- Node-RED nodes: node-red-node-serialport and node-red-dashboard

## Setup

Connect the Arduino to the computer with USB

Open a terminal in the ArrowRush project folder and run node-red

Open `http://localhost:1880` and import the project flow, in the node-red folder

 Set the serial nodes to the Arduino's COM port and 9600 baud.

Click Deploy, then open `http://localhost:1880/ui`.



# Proccess + Reflection
I planned ArrowRush as a physical game that combines joystick input,
sensors, an Arduino, and a Node-RED dashboard. The initial plan
included two game modes, player profiles, and a way to compare player
performance.
I built the game modes and menus, then added the
ultrasonic sensor, ligt sensor, dashboard controls, and saved player
statistics. 

One challenge was making the saved data work reliably between
Node-RED and the project files. I learned that an absolute file path
only works for a particular folder on a particular computer. 

I also really strugelled with the presenation, I had to completley rewire everything so it was presenatable.

At one point a page just completley stopped working, ithink because to much data was being sent in, so I had to trouble shoot that.

If I did the project again, I would plan the file structure and
message formats earlier, test each component before combining them,
and document wiring and Node-RED connections as I built them.

I used Arduino and Node-RED documentation, course material, and
ChatGPT as learning and troubleshooting resources.



 https://projecthub.arduino.cc/dadbod/arduino-joystick-to-lcd-display-2840e2
 https://docs.arduino.cc/libraries/liquidcrystal/

https://docs.arduino.cc/tutorials/uno-rev3/AnalogInput/

https://docs.arduino.cc/language-reference/en/functions/advanced-io/pulseIn/

https://docs.arduino.cc/language-reference/

https://flows3.nodered.org/node/node-red-node-serialport

https://flows.nodered.org/node/node-red-dashboard

https://nodered.org/docs/user-guide/editor/workspace/nodes

https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/JSON/parse

https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Array/sort

https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Regular_expressions

https://www.youtube.com/watch?v=ztsKNyuUmzM

https://www.youtube.com/watch?v=SIc6zj06bhQ

https://www.youtube.com/watch?v=ryEFNy1E_LU


