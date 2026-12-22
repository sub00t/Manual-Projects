# Smart Home Device Management System

A C++ console application that simulates the management of smart home devices. The project uses inheritance to organize different device types under a common base class while keeping device-specific functionality separate.

## Overview

The application currently supports two types of devices: a thermostat and a security camera.

Both inherit from the `SmartDevice` base class, which handles shared functionality such as device identification, online status, activation and deactivation.

Each derived class extends the base functionality with its own attributes and operations.

## How It Works

### SmartDevice

The base class contains the common properties and operations shared by all devices.

**Attributes:**
- `deviceID` – Private device identifier.
- `deviceName` – Protected device name.
- `isOnline` – Protected device status.

**Methods:**
- `setDeviceInfo()` – Validates and assigns device information. Device IDs must be positive.
- `turnOn()` – Activates the device.
- `turnOff()` – Deactivates the device.
- `displayStatus()` – Displays general device information.

All devices are initialized with an offline status through the base constructor.

### Thermostat

Inherits publicly from `SmartDevice` and introduces temperature management.

It maintains two temperature values:

- `currentTemperature` – Represents the current room temperature.
- `targetTemperature` – Represents the desired temperature.

Both values are initialized to `22.0°C`.

**Methods:**
- `setTemperature()` – Validates the requested temperature and updates the target value.
- `heatStep()` – Gradually increases the current temperature.
- `coolStep()` – Gradually decreases the current temperature.
- `displayThermostatInfo()` – Displays general device information alongside temperature values.

The temperature must remain within the supported range of -20°C to 50°C. Invalid values trigger another input request.

If the thermostat is offline when a temperature adjustment is requested, it automatically turns on before proceeding.

Temperature changes are simulated in 1°C increments until the target temperature is reached.

### SecurityCamera

Also inherits publicly from `SmartDevice`, adding camera-specific functionality.

It maintains two additional attributes:

- `resolution` – Current camera resolution, initialized to `1080p`.
- `isRecording` – Tracks whether video recording is active, initialized to `false`.

**Methods:**
- `setResolution()` – Changes the camera resolution after validating the input.
- `startRecording()` – Starts video recording and automatically activates the camera if it is offline.
- `stopRecording()` – Stops an active recording.
- `turnOff()` – Stops recording before deactivating the camera.
- `displayCameraInfo()` – Displays general device information, resolution and recording status.

Supported camera resolutions:

- `720p`
- `1080p`
- `2K`
- `4K`

## Example Usage

The following example demonstrates object initialization and the main operations supported by both device types.

```cpp
int main()
{
    Thermostat thermostat(301, "Living Room Thermostat");
    SecurityCamera camera(401, "Front Door Camera");

    // Thermostat operations
    thermostat.turnOn();
    thermostat.setTemperature(25.5);
    thermostat.displayThermostatInfo();

    // Camera operations
    camera.setResolution("4K");
    camera.startRecording();
    camera.displayCameraInfo();

    // Stop recording and shut down devices
    camera.stopRecording();
    camera.turnOff();
    thermostat.turnOff();

    return 0;
}
```

## Technical Details

**Inheritance Structure**

```text
              SmartDevice
              /         \
             /           \
       Thermostat    SecurityCamera
```

- Both derived classes use public inheritance.
- All three classes use parameterized constructors.
- Derived constructors initialize the base class through constructor chaining.
- Shared device functionality is implemented in `SmartDevice`.
- Device-specific attributes and operations are maintained in their respective derived classes.
- Private and protected access specifiers control access to class members.
- Display methods are declared `const` because they do not modify object state.

## Input Validation & Device Behavior

The application includes basic validation and state management:

- Device IDs must be positive integers.
- Temperature values must remain within the supported range.
- Invalid temperature input triggers another input request.
- Camera resolution is restricted to supported formats.
- Recording operations check the current recording state.
- An offline camera is automatically activated when recording is started.
- Turning off a recording camera automatically stops its recording first.
- Thermostat temperature adjustments are simulated through gradual heating and cooling steps.

## Build & Run

**Requirements:** A C++ compiler supporting C++11 or later.

Compile:

```bash
g++ -std=c++11 main.cpp -o smart_home
```

Run on Windows:

```bash
smart_home.exe
```

Run on Linux:

```bash
./smart_home
```

## Project Scope

This project focuses on practicing class design, inheritance, encapsulation, parameterized constructors, constructor chaining and basic business logic in C++ through a practical smart home scenario.
