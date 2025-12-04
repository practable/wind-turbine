# firmware

## Serial Commands

// control commands
{"set":"yaw","to":<int>}	//constrained values between 0 - 120. servo.write signal is angle between 0 - 180 deg MAX
{"set":"pitch","to":<int>}	//constrained values between 0 - 32. servo.write signal is angle between 0 - 180 deg MAX
{"set":"speed","to":<int>}	//between 0 - 180

{"set":"bump"}	//increases motor speed to get turbine going for testing with early prototype

// changing the state directly
{"set":"state","to":"stop"}
{"set":"state","to":"standby"}
{"set":"state","to":"start"}
{"set":"state","to":"setup"}


