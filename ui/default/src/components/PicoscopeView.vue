<template>

    <div id="pico-component" class="container-fluid practable-component d-flex flex-column h-100 min-h-100" @mousedown="setDraggable(false)" @mouseup="setDraggable(true)" @mouseleave="setDraggable(true)">

        <!-- Component Header -->
        <header class="m-0">

            <div class="d-flex flex-wrap justify-content-between">
                
                <!-- Notebook Buttons -->
                <!-- <div class="d-flex">
                    <screen-shot-button class="me-2" id="screenshot-picoscope-image" parentElementID="pico-component" parentComponentName="pico-display"></screen-shot-button>
                </div> -->

                <!-- Title -->
                <div class="d-flex">
                    <h4 class="text-center">Picoscope Display</h4>
                </div> 

                <!-- Save Image & Help Button -->
                <div class="d-flex"> 
                    <download-image-button class="me-2" id="download-picoscope-image" parentCanvasID="pico-canvas" parentComponentName="graph"></download-image-button>
                    <popup-help class="me-2" id="popup-help-graph"></popup-help>
                </div>

            </div>

        </header>

        <!-- Component Body -->
        <article class="m-0 flex-grow-1">

            <!-- Pico Setup -->
            <div class="container">
                <div class="row">

                    <!-- Channel A Setup (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            <div class="dropdowm">
                                <button class="button-sm button-dropdown dropdown-toggle" type="button" id="channelA-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Channel A Options">
                                    <span class="text-danger" >Channel A: </span>
                                    <span v-if="channelAOption == 'Off'">Off</span>
                                    <span v-if="channelAOption == 'Auto'">Auto</span>
                                    <span v-if="channelAOption == '20_mV'">±20 mV</span>
                                    <span v-if="channelAOption == '50_mV'">±50 mV</span>
                                    <span v-if="channelAOption == '100_mV'">±100 mV</span>
                                    <span v-if="channelAOption == '200_mV'">±200 mV</span>
                                    <span v-if="channelAOption == '500_mV'">±500 mV</span>
                                    <span v-if="channelAOption == '1_V'">±1 V</span>
                                    <span v-if="channelAOption == '2_V'">±2 V</span>
                                    <span v-if="channelAOption == '5_V'">±5 V</span>
                                    <span v-if="channelAOption == '10_V'">±10 V</span>
                                    <span v-if="channelAOption == '20_V'">±20 V</span>
                                </button>
                                <ul class="dropdown-menu" aria-labelledby="channel-a-dropdown-menu">
                                    <li><a class="dropdown-item" id="channelA-off-select" aria-label="off" @click="setChannelAOption('Off')">Off</a></li>
                                    <li><a class="dropdown-item" id="channelA-auto-select" aria-label="auto" @click="setChannelAOption('Auto')">Auto</a></li>
                                    <li><a class="dropdown-item" id="channelA-20mV-select" aria-label="20mV" @click="setChannelAOption('20_mV')">±20 mV</a></li>
                                    <li><a class="dropdown-item" id="channelA-50mV-select" aria-label="50mV" @click="setChannelAOption('50_mV')">±50 mV</a></li>
                                    <li><a class="dropdown-item" id="channelA-100mV-select" aria-label="100mV" @click="setChannelAOption('100_mV')">±100 mV</a></li>
                                    <li><a class="dropdown-item" id="channelA-200mV-select" aria-label="200mV" @click="setChannelAOption('200_mV')">±200 mV</a></li>
                                    <li><a class="dropdown-item" id="channelA-500mV-select" aria-label="500mV" @click="setChannelAOption('500_mV')">±500 mV</a></li>
                                    <li><a class="dropdown-item" id="channelA-1V-select" aria-label="1V" @click="setChannelAOption('1_V')">±1 V</a></li>
                                    <li><a class="dropdown-item" id="channelA-2V-select" aria-label="2V" @click="setChannelAOption('2_V')">±2 V</a></li>
                                    <li><a class="dropdown-item" id="channelA-5V-select" aria-label="5V" @click="setChannelAOption('5_V')">±5 V</a></li>
                                    <li><a class="dropdown-item" id="channelA-10V-select" aria-label="10V" @click="setChannelAOption('10_V')">±10 V</a></li>
                                    <li><a class="dropdown-item" id="channelA-20V-select" aria-label="20V" @click="setChannelAOption('20_V')">±20 V</a></li>
                                </ul>
                            </div>
                            <svg v-if="hasChannelAChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Trigger Channel Setup (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            <div class="dropdowm">
                                <button class="button-sm button-dropdown dropdown-toggle" type="button" id="trigger-channel-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Trigger Channel">
                                    Trigger:
                                    <span v-if="triggerChannel == 'A'">Channel A</span>
                                    <span v-if="triggerChannel == 'B'">Channel B</span>
                                </button>
                                <ul class="dropdown-menu" aria-labelledby="trigger-channel-dropdown-menu">
                                    <li><a class="dropdown-item" id="trigger-channel-a-select" aria-label="Channel A" @click="triggerChannel = 'A'">Channel A</a></li>
                                    <li><a class="dropdown-item" id="trigger-channel-b-select" aria-label="Channel B" @click="triggerChannel = 'B'">Channel B</a></li>
                                </ul>
                            </div>
                            <svg v-if="hasTriggerChannelChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Trigger Threshold Setup (UI)-->
                    <div class="col px-0 d-flex align-items-center justify-content-center">
                        <div class="d-flex align-items-center justify-content-center">
                            <label for="triggerThreshold" class="m-2">Threshold:</label>
                            <input
                                id="triggerThreshold"
                                type="number"
                                v-model.number="triggerThreshold"
                                class="border p-1 rounded text-center"
                                style="min-width: 10px; max-width: 60px;"
                                min="0"
                                max="20"
                                step="0.1"
                            />
                            <span class="ms-1">V</span>
                            <svg v-if="hasTriggerThresholdChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Scope Value Setup (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            <div class="dropdowm">
                                <button class="button-sm button-dropdown dropdown-toggle" type="button" id="scope-value-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Scope Value">
                                    Scope:
                                    <span v-if="scopeValue == '1'">1 us/div</span>
                                    <span v-if="scopeValue == '2'">2 us/div</span>
                                    <span v-if="scopeValue == '5'">5 us/div</span>
                                    <span v-if="scopeValue == '10'">10 us/div</span>
                                    <span v-if="scopeValue == '20'">20 us/div</span>
                                    <span v-if="scopeValue == '50'">50 us/div</span>
                                    <span v-if="scopeValue == '100'">100 us/div</span>
                                    <span v-if="scopeValue == '200'">200 us/div</span>
                                    <span v-if="scopeValue == '500'">500 us/div</span>
                                    <span v-if="scopeValue == '1000'">1 ms/div</span>
                                    <span v-if="scopeValue == '2000'">2 ms/div</span>
                                    <span v-if="scopeValue == '5000'">5 ms/div</span>
                                </button>
                                <ul class="dropdown-menu" aria-labelledby="scope-value-dropdown-menu">
                                    <li><a class="dropdown-item" id="1us-select" aria-label="1us" @click="scopeValue = '1'">1 us/div</a></li>
                                    <li><a class="dropdown-item" id="2us-select" aria-label="2us" @click="scopeValue = '2'">2 us/div</a></li>
                                    <li><a class="dropdown-item" id="5us-select" aria-label="5us" @click="scopeValue = '5'">5 us/div</a></li>
                                    <li><a class="dropdown-item" id="10us-select" aria-label="10us" @click="scopeValue = '10'">10 us/div</a></li>
                                    <li><a class="dropdown-item" id="20us-select" aria-label="20us" @click="scopeValue = '20'">20 us/div</a></li>
                                    <li><a class="dropdown-item" id="50us-select" aria-label="50us" @click="scopeValue = '50'">50 us/div</a></li>
                                    <li><a class="dropdown-item" id="100us-select" aria-label="100us" @click="scopeValue = '100'">100 us/div</a></li>
                                    <li><a class="dropdown-item" id="200us-select" aria-label="200us" @click="scopeValue = '200'">200 us/div</a></li>
                                    <li><a class="dropdown-item" id="500us-select" aria-label="500us" @click="scopeValue = '500'">500 us/div</a></li>
                                    <li><a class="dropdown-item" id="1ms-select" aria-label="1ms" @click="scopeValue = '1000'">1 ms/div</a></li>
                                    <li><a class="dropdown-item" id="2ms-select" aria-label="2ms" @click="scopeValue = '2000'">2 ms/div</a></li>
                                    <li><a class="dropdown-item" id="5ms-select" aria-label="5ms" @click="scopeValue = '5000'">5 ms/div</a></li>
                                </ul>
                            </div>
                            <svg v-if="hasScopeValueChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>
                </div>

                <div class="row">

                    <!-- Channel A Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasChannelAChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Channel A: {{ getPicoChannelASetup }})
                        </div>
                    </div>

                    <!-- Trigger Channel Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasTriggerChannelChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Trigger: Channel {{ picoTriggerChannel }})
                        </div>
                    </div>

                    <!-- Trigger Threshold Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasTriggerThresholdChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Threshold: {{ picoTriggerThreshold }} V)
                        </div>
                    </div>

                    <!-- Scope Value Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasScopeValueChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Scope: {{ getPicoScopeValue }})
                        </div>
                    </div>
                </div>

                <div class="row">

                    <!-- Channel B Setup (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            <div class="dropdowm">
                                <button class="button-sm button-dropdown dropdown-toggle" type="button" id="channelB-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Channel B Options">
                                    <span class="text-primary" >Channel B: </span>
                                    <span v-if="channelBOption == 'Off'">Off</span>
                                    <span v-if="channelBOption == 'Auto'">Auto</span>
                                    <span v-if="channelBOption == '20_mV'">±20 mV</span>
                                    <span v-if="channelBOption == '50_mV'">±50 mV</span>
                                    <span v-if="channelBOption == '100_mV'">±100 mV</span>
                                    <span v-if="channelBOption == '200_mV'">±200 mV</span>
                                    <span v-if="channelBOption == '500_mV'">±500 mV</span>
                                    <span v-if="channelBOption == '1_V'">±1 V</span>
                                    <span v-if="channelBOption == '2_V'">±2 V</span>
                                    <span v-if="channelBOption == '5_V'">±5 V</span>
                                    <span v-if="channelBOption == '10_V'">±10 V</span>
                                    <span v-if="channelBOption == '20_V'">±20 V</span>
                                </button>
                                <ul class="dropdown-menu" aria-labelledby="channel-b-dropdown-menu">
                                    <li><a class="dropdown-item" id="channelB-off-select" aria-label="off" @click="setChannelBOption('Off')">Off</a></li>
                                    <li><a class="dropdown-item" id="channelB-auto-select" aria-label="auto" @click="setChannelBOption('Auto')">Auto</a></li>
                                    <li><a class="dropdown-item" id="channelB-20mV-select" aria-label="20mV" @click="setChannelBOption('20_mV')">±20 mV</a></li>
                                    <li><a class="dropdown-item" id="channelB-50mV-select" aria-label="50mV" @click="setChannelBOption('50_mV')">±50 mV</a></li>
                                    <li><a class="dropdown-item" id="channelB-100mV-select" aria-label="100mV" @click="setChannelBOption('100_mV')">±100 mV</a></li>
                                    <li><a class="dropdown-item" id="channelB-200mV-select" aria-label="200mV" @click="setChannelBOption('200_mV')">±200 mV</a></li>
                                    <li><a class="dropdown-item" id="channelB-500mV-select" aria-label="500mV" @click="setChannelBOption('500_mV')">±500 mV</a></li>
                                    <li><a class="dropdown-item" id="channelB-1V-select" aria-label="1V" @click="setChannelBOption('1_V')">±1 V</a></li>
                                    <li><a class="dropdown-item" id="channelB-2V-select" aria-label="2V" @click="setChannelBOption('2_V')">±2 V</a></li>
                                    <li><a class="dropdown-item" id="channelB-5V-select" aria-label="5V" @click="setChannelBOption('5_V')">±5 V</a></li>
                                    <li><a class="dropdown-item" id="channelB-10V-select" aria-label="10V" @click="setChannelBOption('10_V')">±10 V</a></li>
                                    <li><a class="dropdown-item" id="channelB-20V-select" aria-label="20V" @click="setChannelBOption('20_V')">±20 V</a></li>
                                </ul>
                            </div>
                            <svg v-if="hasChannelBChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Trigger Direction Setup (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            <div class="dropdowm">
                                <button class="button-sm button-dropdown dropdown-toggle" type="button" id="trigger-direction-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Trigger Direction">
                                    Direction:
                                    <span v-if="triggerDirection == 'rising'">Rising</span>
                                    <span v-if="triggerDirection == 'falling'">Falling</span>
                                </button>
                                <ul class="dropdown-menu" aria-labelledby="trigger-direction-dropdown-menu">
                                    <li><a class="dropdown-item" id="trigger-rising-select" aria-label="Rising" @click="triggerDirection = 'rising'">Rising</a></li>
                                    <li><a class="dropdown-item" id="trigger-falling-select" aria-label="Falling" @click="triggerDirection = 'falling'">Falling</a></li>
                                </ul>
                            </div>
                            <svg v-if="hasTriggerDirectionChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Trigger Delay Setup (UI)-->
                    <div class="col px-0 d-flex align-items-center justify-content-center">
                        <div class="d-flex align-items-center justify-content-center">
                            <label for="triggerDelay" class="m-2">Delay:</label>
                            <input
                                id="triggerDelay"
                                type="number"
                                v-model.number="triggerDelay"
                                class="border p-1 rounded"
                                style="min-width: 10px; max-width: 60px;"
                                min="-100"
                                max="100"
                                step="1"
                            /> %
                            <svg v-if="hasTriggerDelayChanged"
                                class="exclamation-icon" xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" role="img" aria-label="Warning" >
                                <title>Value has Changed</title>
                                <path d="M12 3.5L21 19.5H3L12 3.5Z"/>
                                <path d="M12 9v5"/>
                                <circle cx="12" cy="17" r="1.1" fill="currentColor" stroke="none"/>
                            </svg>
                        </div>
                    </div>

                    <!-- Buttons Reading (UI)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="d-flex px-0 align-items-center justify-content-center">  
                            <button class="button-sm button-primary" type="button" id="start-picoscope-button" @click="startPicoscope">Start</button>
                            <button class="button-sm button-danger" type="button" id="stop-picoscope-button" @click="stopPicoscope">Stop</button>
                            <button class="button-sm button-warning" type="button" id="reset-picoscope-button" @click="resetPicoscope">Reset</button>
                        </div>
                    </div>
                </div>

                <div class="row">

                    <!-- Channel B Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasChannelBChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Channel B: {{ getPicoChannelBSetup }})
                        </div>
                    </div>

                    <!-- Trigger Direction Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasTriggerDirectionChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Direction: {{ picoTriggerDirection }})
                        </div>
                    </div>

                    <!-- Trigger Delay Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div v-if="hasTriggerDelayChanged" class="col d-flex px-0 align-items-center justify-content-center">
                            (Delay: {{ picoTriggerDelay }} %)
                        </div>
                    </div>

                    <!-- Reading Status (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">                    
                        <div class="d-flex px-0 align-items-center justify-content-center">
                            Status: {{ getPicoStatus }}
                            <img class="mx-2" id='red-light' src='/images/red-light.png' width='20' height='20' :hidden="getPicoStatus == 'Idle'"> 
                        </div>
                    </div>
                </div>
            </div>

            <!-- Graphs -->
            <div class="d-flex flex-row justify-content-center align-items-center w-100">
                <canvas id="pico-canvas" ref="picoCanvas" width="900" height="380" class="border border-dark rounded my-2"></canvas>
            </div>

            <!-- Canvas Controls -->
            <div class="row justify-content-center">

                <!-- Information -->
                <div class="col d-flex px-1 align-items-center justify-content-center">
                    
                    <!-- Sampling Interval Setup (Pico)-->
                    <div class="col px-0 d-flex align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            Sampling Interval: {{ getPicoSamplingInterval }}
                        </div>
                    </div>

                    <!-- Number Samples Setup (Pico)-->
                    <div class="col px-0 align-items-center justify-content-center">
                        <div class="col d-flex px-0 align-items-center justify-content-center">
                            Total Samples: {{ picoNumSamples }}
                        </div>
                    </div>
                </div>

                <!-- WebSocket Controls -->
                <div v-if="true" class="col d-flex px-1 align-items-center justify-content-center">
                    <div class="col d-flex px-0 align-items-center justify-content-center">
                        <div class="dropdowm">
                            <button class="button-sm button-dropdown dropdown-toggle" type="button" id="scope-value-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Scope Value">
                                Scope:
                                <span v-if="webSocketUrl == 'ws://10.42.0.38:8765/ws/data-pico'">10.42.0.38:8765</span>
                                <span v-if="webSocketUrl == 'ws://10.42.0.238:8765/ws/data-pico'">10.42.0.238:8765</span>
                                <span v-if="webSocketUrl == 'practable'">practable</span>
                            </button>
                            <ul class="dropdown-menu" aria-labelledby="scope-value-dropdown-menu">
                                <li><a class="dropdown-item" id="10.42.0.38-select" aria-label="10.42.0.38" @click="webSocketUrl = 'ws://10.42.0.38:8765/ws/data-pico'">10.42.0.38:8765</a></li>
                                <li><a class="dropdown-item" id="10.42.0.238-select" aria-label="10.42.0.238" @click="webSocketUrl = 'ws://10.42.0.238:8765/ws/data-pico'">10.42.0.238:8765</a></li>
                                <li><a class="dropdown-item" id="practable-select" aria-label="practable" @click="webSocketUrl = 'practable'">practable</a></li>
                            </ul>
                        </div>
                    </div>
                </div>

                <!-- X Axis Controls -->
                <div class="col d-flex px-1 align-items-center justify-content-center">
                    <div v-if="false" class="dropdowm me-2">
                        <button class="button-sm button-dropdown dropdown-toggle" type="button" id="x-axis-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="X Axis">
                            X Axis:
                            <span v-if="xAxisLimits == '1e-6'">1 us</span>
                            <span v-if="xAxisLimits == '2e-6'">2 us</span>
                            <span v-if="xAxisLimits == '5e-6'">5 us</span>
                            <span v-if="xAxisLimits == '10e-6'">10 us</span>
                            <span v-if="xAxisLimits == '20e-6'">20 us</span>
                            <span v-if="xAxisLimits == '20e-3'">20 ms</span>
                            <span v-if="xAxisLimits == fitToDataValue">Fit to Data</span>
                        </button>
                        <ul class="dropdown-menu" aria-labelledby="x-axis-dropdown-menu">
                            <li><a class="dropdown-item" id="1us-select" aria-label="1us" @click="setXAxisLimits('1e-6')">1 us</a></li>
                            <li><a class="dropdown-item" id="2us-select" aria-label="2us" @click="setXAxisLimits('2e-6')">2 us</a></li>
                            <li><a class="dropdown-item" id="5us-select" aria-label="5us" @click="setXAxisLimits('5e-6')">5 us</a></li>
                            <li><a class="dropdown-item" id="10us-select" aria-label="10us" @click="setXAxisLimits('10e-6')">10 us</a></li>
                            <li><a class="dropdown-item" id="20us-select" aria-label="20us" @click="setXAxisLimits('20e-6')">20 us</a></li>
                            <li><a class="dropdown-item" id="20ms-select" aria-label="20ms" @click="setXAxisLimits('20e-3')">20 ms</a></li>
                        </ul>
                    </div>
                    <button class="button-sm button-secondary" :class="{active: xAxisLimits == fitToDataValue}" @click="fitToData">Fit to Data</button>
                    <button class="button-sm button-primary" @click="zoomToSelection" :disabled="!measureLine1 || !measureLine2">Zoom</button>
                </div>

                <!-- Channel Plotting Selection -->
                <div class="col d-flex px-1 align-items-center justify-content-center">
                    <div class="dropdowm">
                        <button class="button-sm button-dropdown dropdown-toggle" type="button" id="plot-channel-dropdown" data-bs-toggle="dropdown" aria-expanded="false" title="Plot Channel">
                            Plot:
                            <span v-if="plottedChannel == 'channelA'">Channel A</span>
                            <span v-if="plottedChannel == 'channelB'">Channel B</span>
                            <span v-if="plottedChannel == 'channelAB'">Channel A & B</span>
                        </button>
                        <ul class="dropdown-menu" aria-labelledby="pwm-dropdown-menu">
                            <li><a class="dropdown-item" id="channel-a-select" aria-label="Channel A" @click="plotChannel('channelA')">Channel A</a></li>
                            <li><a class="dropdown-item" id="channel-b-select" aria-label="Channel B" @click="plotChannel('channelB')">Channel B</a></li>
                            <li><a class="dropdown-item" id="channel-ab-select" aria-label="Channel A and B" @click="plotChannel('channelAB')">Channel A & B</a></li>
                        </ul>
                    </div>
                    <button class="button-sm button-secondary" @click="clearPlot">Clear Display</button>
                </div>

                <!-- Download CSV -->
                <div class="col d-flex px-1 align-items-center justify-content-center">
                    <button type='button' class="button-xsm button-primary" aria-label="download csv" id="download-data-button" title="Download Data" @click="downloadData">Download Data</button>
                </div>
            </div>

        </article>

        <!-- Component Footer -->
        <footer class="m-0">

            <!-- Message -->
            <div>
                <h3>{{ systemMessage }}</h3>
            </div>
            <div :class="getErrorClass">
                <h3>{{ errorMessage }}</h3>
            </div>

        </footer>

    </div>

</template>

<script>

import { mapActions, mapGetters } from 'vuex';

import DownloadImageButton from './elements/DownloadImageButton.vue';
import PopupHelp from './elements/PopupHelp.vue';
// import ScreenShotButton from './elements/ScreenShotButton.vue';

export default {

    name: 'PicoscopeView',

    components: {
        DownloadImageButton,
        PopupHelp,
        // ScreenShotButton,
    },

    props: {
        url: {
            type: String,
            required: true,
        },
    },

    data() {
        return {
            socket: null,
            device: '',
            channelA: [],
            channelB: [],
            myWs: null,

            error: '',
            message: '',

            // Commands (from UI)
            hasStarted: false,
            readingMode: 'blockTriggeredMode',
            channelAOption: 'Off',
            channelBOption: 'Off',
            scopeValue: '2000',
            scopeUnit: 'ms',
            numSamples: 1000,
            collectTime: 1,
            triggerChannel: 'A',
            triggerDirection: 'rising',
            triggerThreshold: 3.3,
            triggerDelay: -10,
            triggerTime: 1,  // Not used for now

            // Pico Status (from Pico)
            picoStatus: '--',
            picoChannelASetup: '--',
            picoChannelBSetup: '--',
            picoReadingMode: '--',
            picoNumSamples: '--',
            picoScopeValue: '--',
            picoSamplingInterval: '--',
            picoCollectingTime: '--',
            picoTriggerChannel: '--',
            picoTriggerDirection: '--',
            picoTriggerThreshold: '--',
            picoTriggerDelay: '--',

            // For axis and draggable lines
            plottedChannel: 'channelAB',
            offsetYAxis: 0,
            hoverX: null,
            measureLine1: null,
            measureLine2: null,
            isDraggingLine1: false,
            isDraggingLine2: false,
            maxYAxis: 5,
            minYAxis: -5,
            xAxisLimits: 20e-3, // ms
            yAxisLimits: 10,   // V (±yAxisRange)
            yAxisLimitsUnits: 'V',
            fitToDataValue: 'fit-to-data', // special value for fit-to-data mode

            // Plot state
            isDataReadyToPlot: false,

            // websockets
            webSocketUrl: 'practable',
            ws1: 'ws://10.42.0.38:8765/ws/data-pico',
            ws2: 'ws://10.42.0.238:8765/ws/data-pico',
            ws3: 'practable',

        };
    },

    computed: {
        getErrorClass() {
            if(this.error == ''){
                return "";
            } else {
                return "error-message panel-body border border-danger";
            }
        },

        errorMessage() {
            if (this.error == '') {
                return '';
            } else {
                return this.error;
            }
        },

        systemMessage() {
            if (this.hasStarted) {
                return this.message;
            } else {
                this.message = '';
                return this.message;
            }
        },

        // Change Detection
        hasChannelAChanged() {
            return (this.channelAOption != this.picoChannelASetup.range) && (this.hasStarted) && (this.device != '');
        },

        hasChannelBChanged() {
            return (this.channelBOption != this.picoChannelBSetup.range) && (this.hasStarted) && (this.device != '');
        },

        hasTriggerChannelChanged() {
            return (this.triggerChannel != this.picoTriggerChannel) && (this.hasStarted) && (this.device != '');
        },

        hasTriggerDirectionChanged() {
            return (this.triggerDirection.toLowerCase() != this.picoTriggerDirection) && (this.hasStarted) && (this.device != '');
        },

        hasTriggerThresholdChanged() {
            return (this.triggerThreshold != this.picoTriggerThreshold) && (this.hasStarted) && (this.device != '');
        },

        hasTriggerDelayChanged() {
            return (this.triggerDelay != this.picoTriggerDelay) && (this.hasStarted) && (this.device != '');
        },

        hasScopeValueChanged() {
            return (this.scopeValue != this.picoScopeValue) && (this.hasStarted) && (this.device != '');
        },

        // Pico Getters
        getPicoStatus() {
            return this.hasStarted ? this.picoStatus : "Idle"
        },

        getPicoChannelASetup() {
            if (this.picoChannelASetup.enabled) {
                if(this.picoChannelASetup.range == 'Off' || this.picoChannelASetup.range == 'Auto') {
                    return this.picoChannelASetup.range;
                } else {
                    return '±' + this.picoChannelASetup.range.replace('_','');
                }
            } else {
                return 'Off';
            }
        },

        getPicoChannelBSetup() {
            if (this.picoChannelBSetup.enabled) {
                if(this.picoChannelBSetup.range == 'Off' || this.picoChannelBSetup.range == 'Auto') {
                    return this.picoChannelBSetup.range;
                } else {
                    return '±' + this.picoChannelBSetup.range.replace('_','');
                }
            } else {
                return 'Off';
            }
        },

        getPicoScopeValue() {
            if (this.picoScopeValue == '--') {
                return '-- us/div';
            }
            if (this.picoScopeValue < 1000) {
                return this.picoScopeValue + " us/div";
            } else if (this.picoScopeValue < 1e6) {
                return (this.picoScopeValue / 1000).toFixed(3).replace(/\.?0+$/, "") + " ms/div";
            } else if (this.picoScopeValue < 1e9) {
                return (this.picoScopeValue / 1e6).toFixed(3).replace(/\.?0+$/, "") + " s/div";
            }
        },

        getPicoSamplingInterval() {
            if (this.picoSamplingInterval == '--') {
                return '-- ns';
            }
            if (this.picoSamplingInterval < 1000) {
                return this.picoSamplingInterval + " ns";
            } else if (this.picoSamplingInterval < 1e6) {
                return (this.picoSamplingInterval / 1000).toFixed(3).replace(/\.?0+$/, "") + " µs";
            } else if (this.picoSamplingInterval < 1e9) {
                return (this.picoSamplingInterval / 1e6).toFixed(3).replace(/\.?0+$/, "") + " ms";
            } else {
                return (this.picoSamplingInterval / 1e9).toFixed(3).replace(/\.?0+$/, "") + " s";
            }
        },

    },

    watch: {    
        url() {
            try{
                if(this.url != ''){
                    console.log('URL obtained');
                } else {
                    console.log('disconneting: ' + this.url);
                }
            } catch(e) {
                console.log(e);
            }
        },
    },

    methods: {
        ...mapActions([
            'setDraggable',
        ]),

        startPicoscope() {
            if (!this.hasStarted) {
                if (this.channelAOption == 'Off' && this.channelBOption == 'Off') {
                    this.error = 'Please, select a channel';
                    return;
                }
                this.error = '';
                this.hasStarted = true;
                this.isDataReadyToPlot = false;
                // this.connectWebSocket();
                this.connectToPico();
            }
        },

        stopPicoscope() {
            if (this.hasStarted) {
                if (this.picoSocket) this.picoSocket.send("STOP"); // this.socket.close();
            }
            this.hasStarted = false;
        },

        resetPicoscope() {
            this.channelAOption = 'Off';
            this.channelBOption = 'Off';
            this.triggerChannel = 'A';
            this.triggerDirection = 'rising';
            this.triggerThreshold = 3.3;
            this.triggerDelay = -10;
            this.scopeValue = 2000;
            this.numSamples = 1000;
            this.collectTime = 1;
            this.readingMode = 'blockTriggeredMode';
            this.plottedChannel = 'channelAB';
        },

        setChannelAOption(setup) {
            this.channelAOption = setup;
            if (setup == 'Off' || setup == 'Auto') {
                this.yAxisLimits = '10';
                this.yAxisLimitsUnits = 'V';
            }
            else {
                this.yAxisLimits = setup.split('_')[0];
                this.yAxisLimitsUnits = setup.split('_')[1];
            }
            this.drawPicoscopeData();
        },

        setChannelBOption(setup) {
            this.channelBOption = setup;
            if (setup == 'Off' || setup == 'Auto') {
                this.yAxisLimits = '10';
                this.yAxisLimitsUnits = 'V';
            }
            else {
                this.yAxisLimits = setup.split('_')[0];
                this.yAxisLimitsUnits = setup.split('_')[1];
            }
            this.drawPicoscopeData();
        },

        channelASetup() {
            const channelSetup = {
                enabled: this.channelAOption != 'Off',
                range: this.channelAOption
            }
            return channelSetup
        },

        channelBSetup() {
            const channelSetup = {
                enabled: this.channelBOption != 'Off',
                range: this.channelBOption
            };
            return channelSetup;
        },

        modeSetup() {
            const modeSetup = {
                mode: 'blockTriggered',
                samples: this.numSamples,
                scope: this.scopeValue,
                channel: this.triggerChannel,
                direction: this.triggerDirection,
                threshold: this.triggerThreshold,
                delay: this.triggerDelay,
            };
            return modeSetup;
        },

        connectToPico(){
            let _store = this.$store;
            let _this = this;

            console.log(this.picoSocket);

            if(this.picoSocket == null) {
                this.picoSocket = new WebSocket(this.url);
                _store.dispatch('setPicoSocket', this.picoSocket);

                this.picoSocket.onopen = () => {
                    console.log('pico connection opened');
                    if (this.webSocketUrl == 'practable') {
                        const request = {
                            command: 'get_block_triggered_data',
                            setup: {
                                mode: this.modeSetup(),
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                            }
                        };
                        this.picoSocket.send(JSON.stringify(request));
                        this.message += ' (Block Trigger Mode)';
                    }           
                };
            }
            else {
                console.log('pico socket already connected');
                if (this.webSocketUrl == 'practable') {
                    const request = {
                        command: 'get_block_triggered_data',
                        setup: {
                            mode: this.modeSetup(),
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                        }
                    };
                    this.picoSocket.send(JSON.stringify(request));
                    this.message += ' (Block Trigger Mode)';
                } 
            }

            // this.picoSocket = new WebSocket(this.url);
            // _store.dispatch('setPicoSocket', this.picoSocket);

            // this.picoSocket.onopen = () => {
            //     console.log('pico connection opened');
            //     if (this.webSocketUrl == 'practable') {
            //         const request = {
            //             command: 'get_block_triggered_data',
            //             setup: {
            //                 mode: this.modeSetup(),
            //                 channelA: this.channelASetup(),
            //                 channelB: this.channelBSetup(),
            //             }
            //         };
            //         this.picoSocket.send(JSON.stringify(request));
            //         this.message += ' (Block Trigger Mode)';
            //     }           
            // };

            this.picoSocket.onmessage = (event) => {
                try {
                    var message = JSON.parse(event.data);

                    if(message.error){
                        _this.hasStopped(message.error);
                    }
                    else {
                        const data = JSON.parse(event.data);

                        this.device = data.device_name;
                        this.picoStatus = data.device_status;
                        this.picoReadingMode = data.reading_mode;
                        this.picoNumSamples = data.num_samples;
                        this.picoSamplingInterval = data.sampling_interval;  // in ns
                        this.picoCollectingTime = data.collection_time;
                        this.picoChannelASetup = data.channel_a_setup;
                        this.picoChannelBSetup = data.channel_b_setup;
                        this.picoTriggerChannel = data.trigger_channel;
                        this.picoTriggerDirection = data.trigger_direction;
                        this.picoTriggerThreshold = data.trigger_threshold;
                        this.picoTriggerDelay = data.trigger_delay;
                        this.picoScopeValue = data.scope_value;
                        
                        // Convert mV to V for plotting and export
                        this.channelA = (data.channel_a_values || []).map(v => v / 1000);
                        this.channelB = (data.channel_b_values || []).map(v => v / 1000);

                        this.isDataReadyToPlot = true;
                        this.drawPicoscopeData();

                        this.fitToData();
                    }
                } catch (err) {
                    console.log(err);
                    this.error = 'Failed to parse message:' + err;
                }
            };

            this.picoSocket.onerror = (err) => {
                console.log(err);
                this.error = 'WebSocket error:' + err;
            };

            this.picoSocket.onclose = () => {
                this.message = 'WebSocket closed';
            };

            // this.socket = this.picoSocket;

            // const ws = this.$store.getters.getDataSocket;
            // // _store.dispatch('setDataSocket', this.dataSocket);
            // const request = {
            //     command: 'get_pico_data',
            // };
            // ws.send(JSON.stringify(request));
        },

        connectWebSocket() {
            // Old Version
            let ws = null;

            // New Version
            if (this.webSocketUrl != 'practable') {
                ws = this.$store.getters.getDataSocket;
                this.myWs = ws;
                this.message = 'WebSocket connected';

                this.channelA = [];
                this.channelB = [];
                if (this.readingMode == 'blockMode') {
                    const request = {
                        command: 'get_block_data',
                        setup: {
                            samples: this.numSamples,
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Block Mode)';
                } else if (this.readingMode == 'triggerMode') {
                    const request = {
                        command: 'get_trigger_data',
                        setup: {
                            samples: this.numSamples,
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                            direction: this.direction,
                            threshold: this.threshold,
                            delay: this.delay,
                            maxRange: 10,
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Trigger Mode)';
                } else if (this.readingMode == 'blockTriggeredMode') {
                    const request = {
                        command: 'get_block_triggered_data',
                        setup: {
                            mode: this.modeSetup(),
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Trigger Mode)';
                } else if (this.readingMode == 'trigger2Mode') {
                    const request = {
                        command: 'get_trigger2_data',
                        setup: {
                            samples: this.numSamples,
                            time: 100,  // not used
                            collectTime: this.collectTime,  // not used
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                            direction: this.direction,
                            threshold: this.threshold,
                            delay: this.delay,
                            maxRange: 10,  // not used
                            triggerTime: this.triggerTime,  // not used
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Trigger2 Mode)';
                } else if (this.readingMode == 'streamingMode') {
                    const request = {
                        command: 'get_streaming_data',
                        setup: {
                            samples: this.numSamples,
                            time: 10,
                            collectTime: this.collectTime,
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Streaming Mode)'
                } else if (this.readingMode == 'streaming2Mode') {
                    const request = {
                        command: 'get_streamingTrigger_data',
                        setup: {
                            samples: this.numSamples,
                            time: 10,
                            collectTime: this.collectTime,
                            channelA: this.channelASetup(),
                            channelB: this.channelBSetup(),
                            direction: this.direction,
                            threshold: this.threshold,
                            delay: this.delay,
                            maxRange: 10,
                        }
                    };
                    ws.send(JSON.stringify(request));
                    this.message += ' (Streaming Trigger Mode)'
                } else {
                    this.error = 'Reading Mode Invalid'
                }
            }
            else {
                
                ws = new WebSocket(this.$store.getters.getPicoDataURL);
                this.$store.dispatch('setPicoDataURLObtained', ws);
                this.myWs = ws;
                
                ws.onopen = () => {
                    this.message = 'WebSocket connected';

                    this.channelA = [];
                    this.channelB = [];
                    if (this.readingMode == 'blockMode') {
                        const request = {
                            command: 'get_block_data',
                            setup: {
                                samples: this.numSamples,
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Block Mode)';
                    } else if (this.readingMode == 'triggerMode') {
                        const request = {
                            command: 'get_trigger_data',
                            setup: {
                                samples: this.numSamples,
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                                direction: this.direction,
                                threshold: this.threshold,
                                delay: this.delay,
                                maxRange: 10,
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Trigger Mode)';
                    } else if (this.readingMode == 'blockTriggeredMode') {
                        const request = {
                            command: 'get_block_triggered_data',
                            setup: {
                                mode: this.modeSetup(),
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Trigger Mode)';
                    } else if (this.readingMode == 'trigger2Mode') {
                        const request = {
                            command: 'get_trigger2_data',
                            setup: {
                                samples: this.numSamples,
                                time: 100,  // not used
                                collectTime: this.collectTime,  // not used
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                                direction: this.direction,
                                threshold: this.threshold,
                                delay: this.delay,
                                maxRange: 10,  // not used
                                triggerTime: this.triggerTime,  // not used
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Trigger2 Mode)';
                    } else if (this.readingMode == 'streamingMode') {
                        const request = {
                            command: 'get_streaming_data',
                            setup: {
                                samples: this.numSamples,
                                time: 10,
                                collectTime: this.collectTime,
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Streaming Mode)'
                    } else if (this.readingMode == 'streaming2Mode') {
                        const request = {
                            command: 'get_streamingTrigger_data',
                            setup: {
                                samples: this.numSamples,
                                time: 10,
                                collectTime: this.collectTime,
                                channelA: this.channelASetup(),
                                channelB: this.channelBSetup(),
                                direction: this.direction,
                                threshold: this.threshold,
                                delay: this.delay,
                                maxRange: 10,
                            }
                        };
                        ws.send(JSON.stringify(request));
                        this.message += ' (Streaming Trigger Mode)'
                    } else {
                        this.error = 'Reading Mode Invalid'
                    }
                };
            }
            
            ws.onmessage = (event) => {
                try {
                    const data = JSON.parse(event.data);
                    this.device = data.device_name;
                    this.picoStatus = data.device_status;
                    this.picoReadingMode = data.reading_mode;
                    this.picoNumSamples = data.num_samples;
                    this.picoSamplingInterval = data.sampling_interval;  // in ns
                    this.picoCollectingTime = data.collection_time;
                    this.picoChannelASetup = data.channel_a_setup;
                    this.picoChannelBSetup = data.channel_b_setup;
                    this.picoTriggerChannel = data.trigger_channel;
                    this.picoTriggerDirection = data.trigger_direction;
                    this.picoTriggerThreshold = data.trigger_threshold;
                    this.picoTriggerDelay = data.trigger_delay;
                    this.picoScopeValue = data.scope_value;
                    
                    // Convert mV to V for plotting and export
                    this.channelA = (data.channel_a_values || []).map(v => v / 1000);
                    this.channelB = (data.channel_b_values || []).map(v => v / 1000);

                    this.isDataReadyToPlot = true;
                    this.drawPicoscopeData();

                    this.fitToData();
                } catch (err) {
                    this.error = 'Failed to parse message:' + err;
                }
            };

            ws.onerror = (err) => {
                this.error = 'WebSocket error:' + err;
            };

            ws.onclose = () => {
                this.message = 'WebSocket closed';
            };

            this.socket = ws;
        },

        downloadData() {
            if (!this.channelA.length || !this.channelB.length) return;

            const sampleInterval = this.picoSamplingInterval; // 500 ns sampling interval in seconds
            const lines = ["sample,time (ns),channel_a (V),channel_b (V)"];
            let date = new Date();

            for (let i = 0; i < this.channelA.length; i++) {
                const time = (i * sampleInterval).toFixed(9); // 9 decimals for sub-microsecond accuracy
                const a = this.channelA[i]?.toFixed(6) ?? "";
                const b = this.channelB[i]?.toFixed(6) ?? "";
                lines.push(`${i},${time},${a},${b}`);
            }

            const blob = new Blob([lines.join("\n")], { type: "text/csv" });
            const url = URL.createObjectURL(blob);

            const hiddenElement = document.createElement("a");
            hiddenElement.href = url;
            hiddenElement.target = '_blank';
            hiddenElement.download = `drone-${date.getHours()}-${date.getMinutes()}-picoscope_data.csv`;
            hiddenElement.click();
        },

        plotChannel(channelToPlot) {
            this.plottedChannel = channelToPlot;
            this.drawPicoscopeData();
        },

        setXAxisLimits(axisLimits) {
            this.xAxisLimits = axisLimits;
            this.drawPicoscopeData();
        },

        // setYAxisLimits(axisLimits) {
        //     this.yAxisLimits = axisLimits;
        //     this.drawPicoscopeData();
        // },

        drawPicoscopeData() {
            const canvas = this.$refs.picoCanvas;
            if (!canvas) return;
            const ctx = canvas.getContext('2d');
            ctx.clearRect(0, 0, canvas.width, canvas.height);

            // Determine Y axis limits for each channel
            let yAxisLimitsA = 10, yAxisLimitsUnitsA = 'V';
            let yAxisLimitsB = 10, yAxisLimitsUnitsB = 'V';
            if (this.channelAOption !== 'Off' && this.channelAOption !== 'Auto') {
                yAxisLimitsUnitsA = this.channelAOption.split('_')[1];
                yAxisLimitsA = yAxisLimitsUnitsA == 'V' ? parseFloat(this.channelAOption.split('_')[0]) : parseFloat(this.channelAOption.split('_')[0]/1000);
            }
            if (this.channelBOption !== 'Off' && this.channelBOption !== 'Auto') {
                yAxisLimitsUnitsB = this.channelBOption.split('_')[1];
                yAxisLimitsB = yAxisLimitsUnitsB == 'V' ? parseFloat(this.channelBOption.split('_')[0]) : parseFloat(this.channelBOption.split('_')[0]/1000);
            }

            // X axis time window (in seconds)
            let sampleInterval = 1e-6; // default 1us
            if (this.picoSamplingInterval && !isNaN(this.picoSamplingInterval)) {
                sampleInterval = parseFloat(this.picoSamplingInterval) * 1e-9; // convert ns to s
            }
            const xAxisMax = parseFloat(this.xAxisLimits); // should be in seconds

            // Determine time unit for axis labels
            let timeUnit = 's', timeFactor = 1;
            if (xAxisMax < 1e-6) { timeUnit = 'ns'; timeFactor = 1e9; }
            else if (xAxisMax < 1e-3) { timeUnit = 'μs'; timeFactor = 1e6; }
            else if (xAxisMax < 1) { timeUnit = 'ms'; timeFactor = 1e3; }

            // Draw grid
            ctx.strokeStyle = '#ccc';
            ctx.lineWidth = 0.5;
            const xTicks = 10;
            for (let i = 0; i <= xTicks; i++) {
                const x = (i / xTicks) * canvas.width;
                ctx.beginPath();
                ctx.moveTo(x, 0);
                ctx.lineTo(x, canvas.height);
                ctx.stroke();
            }
            const yTicks = 5;
            for (let j = 0; j <= yTicks; j++) {
                const y = (j / yTicks) * canvas.height;
                ctx.beginPath();
                ctx.moveTo(0, y);
                ctx.lineTo(canvas.width, y);
                ctx.stroke();
            }

            // Draw Channel A (left axis)
            if (this.channelA && this.channelA.length > 1 && this.plottedChannel != 'channelB') {
                ctx.strokeStyle = 'red';
                ctx.lineWidth = 2;
                ctx.beginPath();
                let started = false;
                for (let i = 0; i < this.channelA.length; i++) {
                    const time = i * sampleInterval;
                    if (time < 0 || time > xAxisMax) continue;
                    const x = (time / xAxisMax) * canvas.width;
                    const y = canvas.height - ((this.channelA[i] + yAxisLimitsA) / (2 * yAxisLimitsA)) * canvas.height;
                    if (!started) { ctx.moveTo(x, y); started = true; }
                    else ctx.lineTo(x, y);
                }
                ctx.stroke();
            }

            // Draw Channel B (right axis if both plotted, else left)
            if (this.channelB && this.channelB.length > 1 && this.plottedChannel != 'channelA') {
                ctx.strokeStyle = 'blue';
                ctx.lineWidth = 2;
                ctx.beginPath();
                let started = false;
                for (let i = 0; i < this.channelB.length; i++) {
                    const time = i * sampleInterval;
                    if (time < 0 || time > xAxisMax) continue;
                    const x = (time / xAxisMax) * canvas.width;
                    let y;
                    if (this.plottedChannel === 'channelAB') {
                        y = canvas.height - ((this.channelB[i] + yAxisLimitsB) / (2 * yAxisLimitsB)) * canvas.height;
                    } else {
                        y = canvas.height - ((this.channelB[i] + yAxisLimitsB) / (2 * yAxisLimitsB)) * canvas.height;
                    }
                    if (!started) { ctx.moveTo(x, y); started = true; }
                    else ctx.lineTo(x, y);
                }
                ctx.stroke();
            }

            // Add axis labels
            ctx.fillStyle = 'black';
            ctx.font = '12px Arial';
            ctx.textAlign = 'center';
            for (let i = 0; i <= xTicks; i++) {
                const x = (i / xTicks) * canvas.width;
                const time = (i / xTicks) * xAxisMax * timeFactor;
                ctx.fillText(`${time.toFixed(2)}${timeUnit}`, x, canvas.height - 5);
            }

            // Left Y axis (Channel A or B if only one plotted)
            ctx.textAlign = 'right';
            let yAxisToShow = yAxisLimitsA, yAxisUnitsToShow = yAxisLimitsUnitsA;
            if (this.plottedChannel === 'channelB') {
                yAxisToShow = yAxisLimitsB;
                yAxisUnitsToShow = yAxisLimitsUnitsB;
            }
            for (let j = 0; j <= yTicks; j++) {
                const y = (j / yTicks) * canvas.height;
                const voltage = yAxisToShow - (j / yTicks) * (2 * yAxisToShow);
                ctx.fillText(`${voltage.toFixed(1)}${yAxisUnitsToShow}`, canvas.width - 5, y + 5);
            }
            
            // Right Y axis (Channel B) if both plotted
            if (this.plottedChannel === 'channelAB') {
                ctx.textAlign = 'left';
                for (let j = 0; j <= yTicks; j++) {
                    const y = (j / yTicks) * canvas.height;
                    const voltage = yAxisLimitsB - (j / yTicks) * (2 * yAxisLimitsB);
                    ctx.fillText(`${voltage.toFixed(1)}${yAxisLimitsUnitsB}`, 5, y + 5);
                }
            }

            // Draw hover and measurement lines
            if (this.hoverX !== null && !this.isDraggingLine1 && !this.isDraggingLine2) {
                ctx.strokeStyle = 'green';
                ctx.beginPath();
                ctx.moveTo(this.hoverX, 0);
                ctx.lineTo(this.hoverX, canvas.height);
                ctx.stroke();
                const { channelA, channelB } = this.getValueAtX(this.hoverX);
                ctx.fillStyle = 'red';
                ctx.fillText(`T: ${(this.getTimeAtX(this.hoverX) * timeFactor).toFixed(2)}${timeUnit}`, this.hoverX, 12);
                if (channelA !== null) {
                    ctx.fillText(`Chan A:${channelA.toFixed(2)}${yAxisLimitsUnitsA}`, this.hoverX, 28);
                }
                if (channelB !== null) {
                    ctx.fillText(`Chan B:${channelB.toFixed(2)}${yAxisLimitsUnitsB}`, this.hoverX, 44);
                }
            }
            if (this.measureLine1 !== null) {
                ctx.strokeStyle = 'black';
                ctx.beginPath();
                ctx.moveTo(this.measureLine1, 0);
                ctx.lineTo(this.measureLine1, canvas.height);
                ctx.stroke();
                ctx.fillStyle = 'blue';
                ctx.fillText(`T: ${(this.getTimeAtX(this.measureLine1) * timeFactor).toFixed(2)}${timeUnit}`, this.measureLine1, 28);
                
                // Add voltage values for measurement line 1
                const { channelA: valueA1, channelB: valueB1 } = this.getValueAtX(this.measureLine1);
                if (valueA1 !== null) {
                    ctx.fillText(`Chan A:${valueA1.toFixed(2)}${yAxisLimitsUnitsA}`, this.measureLine1, 44);
                }
                if (valueB1 !== null) {
                    ctx.fillText(`Chan B:${valueB1.toFixed(2)}${yAxisLimitsUnitsB}`, this.measureLine1, 60);
                }
            }
            if (this.measureLine2 !== null) {
                ctx.strokeStyle = 'black';
                ctx.beginPath();
                ctx.moveTo(this.measureLine2, 0);
                ctx.lineTo(this.measureLine2, canvas.height);
                ctx.stroke();
                ctx.fillStyle = 'blue';
                ctx.fillText(`T: ${(this.getTimeAtX(this.measureLine2) * timeFactor).toFixed(2)}${timeUnit}`, this.measureLine2, 28);
                
                // Add voltage values for measurement line 2
                const { channelA: valueA2, channelB: valueB2 } = this.getValueAtX(this.measureLine2);
                if (valueA2 !== null) {
                    ctx.fillText(`Chan A:${valueA2.toFixed(2)}${yAxisLimitsUnitsA}`, this.measureLine2, 44);
                }
                if (valueB2 !== null) {
                    ctx.fillText(`Chan B:${valueB2.toFixed(2)}${yAxisLimitsUnitsB}`, this.measureLine2, 60);
                }
            }
            if (this.measureLine1 !== null && this.measureLine2 !== null) {
                const diff = this.getTimeDifference();
                const midX = (this.measureLine1 + this.measureLine2) / 2;
                ctx.fillStyle = 'red';
                ctx.fillText(`ΔT: ${(diff * timeFactor).toFixed(2)}${timeUnit}`, midX, 44);
                
                // Add voltage differences
                // const { channelA: valueA1, channelB: valueB1 } = this.getValueAtX(this.measureLine1);
                // const { channelA: valueA2, channelB: valueB2 } = this.getValueAtX(this.measureLine2);
                
                // if (valueA1 !== null && valueA2 !== null) {
                //     const voltageDiffA = Math.abs(valueA2 - valueA1);
                //     ctx.fillText(`ΔV A: ${voltageDiffA.toFixed(3)}${yAxisLimitsUnitsA}`, midX, 60);
                // }
                // if (valueB1 !== null && valueB2 !== null) {
                //     const voltageDiffB = Math.abs(valueB2 - valueB1);
                //     ctx.fillText(`ΔV B: ${voltageDiffB.toFixed(3)}${yAxisLimitsUnitsB}`, midX, 76);
                // }
            }
        },

        // Utility methods for axis and lines
        getTimeAtX(x) {
            // Use xAxisRange for dynamic scaling
            return (x / this.$refs.picoCanvas.width) * this.xAxisLimits;
        },

        getValueAtX(x) {
            // Get the voltage value at a specific x position
            // Always return an object shape to avoid destructuring errors
            if (!this.isDataReadyToPlot || (!this.channelA.length && !this.channelB.length)) {
                return { channelA: null, channelB: null };
            }

            const time = this.getTimeAtX(x);
            const sampleInterval = (this.picoSamplingInterval && !isNaN(this.picoSamplingInterval))
                ? parseFloat(this.picoSamplingInterval) * 1e-9
                : 1e-6;
            if (sampleInterval <= 0) {
                return { channelA: null, channelB: null };
            }

            const index = Math.round(time / sampleInterval);
            const maxLen = Math.max(this.channelA.length, this.channelB.length);
            if (index < 0 || index >= maxLen) {
                return { channelA: null, channelB: null };
            }
            
            let valueA = null, valueB = null;
            if (index < this.channelA.length && this.channelA[index] !== undefined) {
                valueA = this.channelA[index];
            }
            if (index < this.channelB.length && this.channelB[index] !== undefined) {
                valueB = this.channelB[index];
            }
            
            return { channelA: valueA, channelB: valueB };
        },

        getTimeDifference() {
            if (this.measureLine1 === null || this.measureLine2 === null) return null;
            const time1 = parseFloat(this.getTimeAtX(this.measureLine1));
            const time2 = parseFloat(this.getTimeAtX(this.measureLine2));
            return Math.abs(time2 - time1);
        },

        updateHover(e) {
            const rect = this.$refs.picoCanvas.getBoundingClientRect();
            const x = e.clientX - rect.left;
            const isNearLine1 = this.measureLine1 !== null && Math.abs(x - this.measureLine1) < 10;
            const isNearLine2 = this.measureLine2 !== null && Math.abs(x - this.measureLine2) < 10;
            if (isNearLine1 || isNearLine2) {
                this.$refs.picoCanvas.style.cursor = 'ew-resize';
            } else {
                this.$refs.picoCanvas.style.cursor = 'default';
            }
            if (this.isDraggingLine1) {
                this.measureLine1 = x;
                this.hoverX = null;
            } else if (this.isDraggingLine2) {
                this.measureLine2 = x;
                this.hoverX = null;
            } else {
                this.hoverX = x;
            }
            this.drawPicoscopeData();
        },

        startDraggingLine1() {
            this.isDraggingLine1 = true;
            this.isDraggingLine2 = false;
            this.hoverX = null;
        },

        startDraggingLine2() {
            this.isDraggingLine1 = false;
            this.isDraggingLine2 = true;
            this.hoverX = null;
        },

        stopDragging() {
            this.isDraggingLine1 = false;
            this.isDraggingLine2 = false;
            this.hoverX = null;
            this.drawPicoscopeData();

        },

        resetZoom() {
            this.xAxisLimits = 1000; // Reset to default X-axis range
            this.drawPicoscopeData();
        },

        fitToData() {
            // Compute the full data range in seconds
            let sampleInterval = 1e-6;
            if (this.picoSamplingInterval && !isNaN(this.picoSamplingInterval)) {
                sampleInterval = parseFloat(this.picoSamplingInterval) * 1e-9;
            }
            let numSamples = Math.max(this.channelA.length, this.channelB.length);
            if (numSamples < 2) numSamples = 2;
            const fullRange = (numSamples - 1) * sampleInterval;
            this.xAxisLimits = fullRange;
            this.drawPicoscopeData();
        },

        clearPlot() {
            this.channelA = [];
            this.channelB = [];
            this.isDataReadyToPlot = false;
            this.drawPicoscopeData();
        },

        zoomToSelection() {
            if (this.measureLine1 === null || this.measureLine2 === null) return;

            const canvas = this.$refs.picoCanvas;
            const x1 = Math.min(this.measureLine1, this.measureLine2);
            const x2 = Math.max(this.measureLine1, this.measureLine2);
            const time1 = (x1 / canvas.width) * this.xAxisLimits;
            const time2 = (x2 / canvas.width) * this.xAxisLimits;
            const zoomedRange = time2 - time1;

            // Avoid too small range or invalid state
            if (zoomedRange < 1e-15) return;

            this.xAxisLimits = zoomedRange;

            // Optionally, you can store the offset (start) time to implement panning or label alignment
            // this.xAxisStart = time1;

            this.drawPicoscopeData();
        },



    },

    mounted() {
        this.drawPicoscopeData();
        // Add mouse event listeners for draggable lines
        this.$refs.picoCanvas.addEventListener('mousemove', this.updateHover);
        this.$refs.picoCanvas.addEventListener('mouseleave', this.stopDragging);
        this.$refs.picoCanvas.addEventListener('mousedown', (e) => {
            const rect = this.$refs.picoCanvas.getBoundingClientRect();
            const x = e.clientX - rect.left;
            if (this.measureLine1 !== null && Math.abs(x - this.measureLine1) < 10) {
                this.startDraggingLine1();
            } else if (this.measureLine2 !== null && Math.abs(x - this.measureLine2) < 10) {
                this.startDraggingLine2();
            } else if (!this.isDraggingLine1 && !this.isDraggingLine2) {
                if (this.measureLine1 === null) {
                    this.measureLine1 = x;
                } else if (this.measureLine2 === null) {
                    this.measureLine2 = x;
                }
            }
            this.drawPicoscopeData();
        });
        this.$refs.picoCanvas.addEventListener('mouseup', this.stopDragging);
    },
    
    beforeDestroy() {
        this.$refs.picoCanvas.removeEventListener('mousemove', this.updateHover);
        this.$refs.picoCanvas.removeEventListener('mouseleave', this.stopDragging);
        this.$refs.picoCanvas.removeEventListener('mousedown', this.startDraggingLine1);
        this.$refs.picoCanvas.removeEventListener('mousedown', this.startDraggingLine2);
        this.$refs.picoCanvas.removeEventListener('mouseup', this.stopDragging);
    }

};

</script>

<style scoped> 

.exclamation-icon {
    width: 24px;
    height: 24px;
    fill: yellow;
    stroke: currentColor;
    stroke-width: 1.8;
    stroke-linecap: round;
    stroke-linejoin: round;
}

</style>