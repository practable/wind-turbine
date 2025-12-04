# firmware

## Serial Commands

Control commands:
```
{"set":"yaw","to":<int>}	//constrained values between 0 - 120. servo.write signal is angle between 0 - 180 deg MAX
{"set":"pitch","to":<int>}	//constrained values between 0 - 32. servo.write signal is angle between 0 - 180 deg MAX
{"set":"speed","to":<int>}	//between 0 - 180
```

Temporary bump state to overcome BLDC motor as generator:
```
{"set":"bump"}	//increases motor speed to get turbine going for testing with early prototype
```

Additional commands available:
```
{"set":"state","to":"stop"}
{"set":"state","to":"standby"}
{"set":"state","to":"start"}
{"set":"state","to":"setup"}
```

