# Smart Home Device Management System

A C++ console application that simulates the management of smart home devices. The project uses inheritance to organize different device types under a common base class while keeping device-specific functionality separate.

## Overview

The application currently supports two types of devices: a thermostat and a security camera.

Both inherit from the `SmartDevice` class, which handles shared functionality such as device identification, online status, activation and deactivation.

Each derived class extends this functionality with its own attributes and operations.

## How It Works

### SmartDevice

The base class contains the common properties and operations shared by all devices.

- `deviceID` – Private device identifier.
- `deviceName` – Device name.
- `isOnline` – Tracks whether the device is active.

It also provides the following methods:

- `setDeviceInfo()` – Validates and assigns device information.
- `turnOn()` – Activates the device.
- `turnOff()` – Deactivates the device.
- `displayStatus()` – Displays general device information.

### Thermostat

Inherits from `SmartDevice` and introduces temperature management.

It maintains two temperature values:

- `currentTemperature`
- `targetTemperature`

The `setTemperature()` method checks the provided value before updating the target temperature. If the thermostat is offline, it automatically activates before applying the setting.

`displayThermostatInfo()` displays both temperature values alongside the general device status.

### SecurityCamera

Also inherits from `SmartDevice`, adding camera-specific functionality.

It maintains:

- `resolution` – Current camera resolution.
- `isRecording` – Recording state.

Available operations:

- `setResolution()` – Changes the camera resolution after validating the input.
- `startRecording()` – Activates the camera if necessary and starts recording.
- `stopRecording()` – Stops an active recording.
- `displayCameraInfo()` – Displays camera status, resolution and recording state.

## Example Usage

The following example shows how both device types are initialized and managed.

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

    camera.stopRecording();

    // Device shutdown
    thermostat.turnOff();
    camera.turnOff();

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
- Shared device operations are implemented in the base class.
- Device-specific attributes are maintained within their respective derived classes.
- Private and protected access specifiers control access to class members.

## Input Validation

The application includes basic validation for device operations:

- Device IDs must be positive.
- Temperature values are checked against the supported range.
- Camera resolution is restricted to supported formats.
- Recording operations check the current recording state.
- Device activation is handled when required by camera recording operations.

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

This project focuses on practicing class design, inheritance, constructor initialization and basic business logic in C++ through a practical smart home scenario.
