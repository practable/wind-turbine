<<<<<<< HEAD
# firmware
=======
# wind-turbine firmware V0.0.0

## Commands Examples
_Commands can be entered in *long form* and *short form* versions_

Long Form:<br>
`{"set":"[CMD]","to":"[value]"}`<br>
Short Form:<br>
`{"[CMD]":"[value]"}`
<br>
<br>
_For commands with authorisation requirements, syntax is as follows:_ <br>
Long Form:<br>
`{"set":"[CMD]","to":"[value]","auth":"[PASSWORD]}`<br>
Short Form:<br>
`{"[CMD]":"[value]", "auth":"[PASSWORD}}`<br>

## Serial Commands
_This list is returned by entering the "help" command_
- NIY = Not Implemented Yet (state may still exist in state machine)
- DNU = Do Not Use (State has not been configured or tested for current FW version)
```
{"fan    ":"FLOAT   ","desc":"Set Fan Speed: 0 - 180"}
{"yaw    ":"FLOAT   ","desc":"Set Yaw Angle: 0 - 180 deg"}
{"pitch  ":"FLOAT   ","desc":"Set Blade Pitch Angle: 0 - 180 deg"}
{"stop   ":"EMPTY   ","desc":"Stop Fan (estop)"}
{"bump   ":"EMPTY   ","desc":"Bump Fan Speed to Bump Speed"}
{"load   ":"BOOL    ","desc":"Set load: True / False"}
{"smooth ":"BOOL    ","desc":"Set Smoothing Caps: True / False"}
{"mt_rntm":"AUTHFLT ","desc":"Set/Reset Motor Runtime (H): FLOAT & AUTH"}
{"gen_rot":"AUTHINT ","desc":"Set/Reset Generator Rotations: UINT & AUTH"}
{"yaw_cmd":"AUTHINT ","desc":"Set/Reset Yaws Commanded: UINT & AUTH"}
{"ptch_cmd":"AUTHINT ","desc":"Set/Reset Pitch Commanded: UINT & AUTH"}
{"sample ":"UINT    ","desc":"Set Samplerate in Hz (dflt: 1) DNU"}
{"print  ":"UINT    ","desc":"Set Print Rate in Hz (dflt: 1) DNU"}
{"stream ":"EMPTY   ","desc":"Start Data Streaming"}
{"endst  ":"EMPTY   ","desc":"End Data Streaming"}
{"secret ":"CSTRING ","desc":"set the secret word"}
{"reset  ":"EMPTY   ","desc":"Reset to Default Condition NIY"}
{"info   ":"EMPTY   ","desc":"print sensor data & status NIY"}
{"help   ":"EMPTY   ","desc":"print commands list"}
```

## Old Commands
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

>>>>>>> develop
