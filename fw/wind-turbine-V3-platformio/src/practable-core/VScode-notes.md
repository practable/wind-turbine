# VScode Notes


Get total number of lines in every file within src
`(Get-ChildItem .\src -Recurse -File | Get-Content | Measure-Object -Line).Lines`

Get Breakdown count per file
```
 Get-ChildItem .\src -Recurse -File -Include *.cpp,*.c,*.h,*.hpp,*.ino | ForEach-Object {
    [PSCustomObject]@{
        Lines = (Get-Content $_.FullName | Measure-Object -Line).Lines
        File  = $_.FullName
    }
} | Sort-Object Lines -Descending
 ``` 


Expected output:
``` 
  417 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\secretObject.cpp         
  403 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonStateMachine.cpp     
  353 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\generator.cpp                           
  313 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonMessenger.cpp        
  303 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\persistantLog.cpp        
  263 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\esc.cpp                                 
  215 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\tasks.cpp                
  139 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\globals.h                
  134 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonReporter.cpp         
  129 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonStateData.h          
  105 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\secretObject.h           
  101 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\servoESP32.cpp                          
   99 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\generator.h                             
   97 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\adc.cpp                                 
   90 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\persistantLog.h          
   82 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\dP_sensor.h                             
   82 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\datastore.h              
   81 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonStateMachine.h       
   76 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\esc.h                                   
   73 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\wind_turbine_fw_V3.x.x-freeRTOSbased.ino
   68 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\globals.cpp              
   68 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\esp32_PinDef.h           
   67 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\dP_sensor.cpp                           
   59 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonMessenger.h          
   53 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\servoESP32.h                            
   49 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\ledCtrl.cpp              
   34 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonError.cpp            
   30 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\libs.h                   
   26 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\ledCtrl.h                
   25 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\analog.h                                
   23 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonError.h              
   21 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\jsonReporter.h           
   20 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\limits.h                 
   17 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\tasks.h                  
   17 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\analog.cpp                              
   13 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\adc.h                                   
   12 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\utilities.cpp            
    7 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\utilities.h              
    3 C:\Users\iwheard\Documents\0000-kicad\projects\wind-turbine\fw\wind-turbine-V3-platformio\src\practable-core\typedefs.h   


```