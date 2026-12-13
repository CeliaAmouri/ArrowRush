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


# Tier 1 checklist

- [x] Create a clear concept with a purpose and intended user.
- [x] Use two different sensors: LDR and ultrasonic sensor.
- [x] Make a physical output react to sensor data.
- [x] Send Arduino data to Node-RED over USB serial.
- [ ] Validate incoming messages and ignore malformed messages.
- [x] Show both sensor readings live on the dashboard.
- [x] Include a chart and a gauge or level indicator.
- [x] Calculate at least two live statistics in Node-RED.
- [x] Show at least one threshold alert on the dashboard.
- [x] Show an analog sensor's raw and converted values and explain
      the conversion.
- [x] Organize the Arduino code into commented functions.

# Tier 2 checklist

- [x] Use at least three input components, including one not used
      in class: the joystick.
- [x] Communicate in both directions between Arduino and Node-RED.
- [x] Add at least two dashboard controls that affect the Arduino.
- [x] Make the threshold adjustable from the dashboard.
- [ ] Calculate at least two richer live statistics.
- [x] Add a statistics reset button.
- [x] Organize the dashboard into at least two pages or tabs.
- [x] Add custom HTML and CSS in a template node.

# Live Stats

- Correct answers, mistakes and misses for each game.
- Accuracy: the percentage of arrows answered correctly.
- Moving average: average accuracy over the latest five games.
- Personal best with timestamp: a player's best result and the
  date and time it was achieved.
- Performance by direction: results for up, down, left and right.
- Games played: completed games for each profile.

# How to run
to be determined?

# Proccess + Reflection
To be completed after projects built


