#include <iostream>
#include <string>

using namespace std;

class SmartDevice {
    private:
        int deviceID;

    protected:
        string deviceName;
        bool isOnline;

    public:
        SmartDevice(int deviceID, string deviceName) {
            setDeviceInfo(deviceID, deviceName);
            isOnline = false;
        }

        void setDeviceInfo(int deviceID, string deviceName) {
            while (deviceID <= 0) {
                cout << "Device ID is Invalid. Please re-enter a valid ID...";

                cin >> deviceID;
            }

            this->deviceID = deviceID;
            this->deviceName = deviceName;
        }

        void turnOn() {
            isOnline = true;
        }

        void turnOff() {
            isOnline = false;
        }

        void displayStatus() const {
            cout << "Device ID: " << deviceID << endl;

            cout << "Device Name: " << deviceName << endl;

            cout << "Device Status: " << (isOnline ? "Online." : "Offline.") << endl;
        }

};

class Thermostat : public SmartDevice {
    private:
        double currentTemperature;
        double targetTemperature;

        void heatStep() {
            
                if (targetTemperature - currentTemperature < 1.0) {
                    currentTemperature = targetTemperature;
                }

                else {
                    currentTemperature += 1.0;
                }

                cout << "Temperature is " << currentTemperature << " C" << endl; 

                if (currentTemperature == targetTemperature) {
                    cout << "Heating process finished. Temperature is: " << currentTemperature << endl;
                }

        }

        void coolStep() {

                if (currentTemperature - targetTemperature < 1.0) {
                    currentTemperature = targetTemperature;
                }

                else {
                    currentTemperature -= 1.0;
                }

                cout << "Temperature is " << currentTemperature << " C" << endl;

                if (currentTemperature == targetTemperature) {
                    cout << "Cooling process finished. Temperature is: " << currentTemperature << endl;
                }

        }

    public:
        Thermostat(int deviceID, string deviceName) : SmartDevice(deviceID, deviceName) {
            currentTemperature = 22.0;
            targetTemperature = 22.0;
        }

        void setTemperature(double temperature) {

            if (!isOnline) {
                cout << "Cannot set temperature. Thermostat is offline." << endl;

                cout << "Thermostat is turning on automatically...";

                turnOn();
            }


           
             while (temperature < -20.0 || temperature > 50.0) {
                cout << "Temperature out of range. Please enter a valid temperature (-20 to 50 C): ";

                cin >> temperature;
            }

            targetTemperature = temperature;
            cout << "Target temperature set to " << targetTemperature << " C" << endl;

            if (currentTemperature < targetTemperature) {
                cout << "Heating process is starting..." << endl;

            }
            
            else if (currentTemperature > targetTemperature) {
                cout << "Cooling process is starting..." << endl;
            }

              
            while (currentTemperature != targetTemperature) {

                if (currentTemperature < targetTemperature) {
                    heatStep();
                }
                
                else if (currentTemperature > targetTemperature) {
                    coolStep();
                }

            }
            
        }

        void displayThermostatInfo() const {
            displayStatus();

            cout << "Current Temperature: " << currentTemperature << endl;

            cout << "Target Temperature: " << targetTemperature << endl;

        }

};

class SecurityCamera : public SmartDevice {
    private:
        string resolution;
        bool isRecording;

    public:
        SecurityCamera(int deviceID, string deviceName) : SmartDevice(deviceID, deviceName) {
            resolution = "1080p";
            isRecording = false;
        }

        void turnOff() {
            if (isRecording) {
                cout << "Camera is recording currently, please wait for recording to stop..." << endl;

                isRecording = false;

                cout << "Recording stopped. Camera will turn off now." << endl;
            }

            isOnline = false;

        }

        void setResolution(string resolution) {
            
            if(!isOnline) {
                cout << "Cannot change resolution. Camera is offline." << endl;

                cout << "Camera is turning on automatically..." << endl;

                turnOn();
            }
            
            while (resolution != "720p" && resolution != "1080p" && resolution != "2K" && resolution != "4K") {

                cout << "Unsupported resolution. Please re-enter a supported resolution... ";

                cin >> resolution;

            }

            this->resolution = resolution;
            cout << "Resolution set to " << this->resolution << "." << endl;

        }

        void startRecording() {
            if (!isOnline) {
                cout << "Cannot start recording. Camera is offline." << endl;

                cout << "Camera is turning on automatically..." << endl;

                turnOn();
            }

            if (isRecording) {
                cout << "Camera is already recording." << endl;

                return;
            }

            isRecording = true;
            cout << "Recording started." << endl;
        }

        void stopRecording() {
            if (!isRecording) {
                cout << "Camera is not currently recording." << endl;

                return;
            }

            isRecording = false;
            cout << "Recording stopped." << endl;

        }

        void displayCameraInfo() const {
            displayStatus();

            cout << "Camera Resolution is: " << resolution << endl;

            cout << "Camera is " << (isRecording ? "recording..." : "not recording...") << endl;
        }

};

int main() {
    
    // Create objects using parameterized constructors.
    Thermostat thermostat(301, "Living Room Thermostat");
    SecurityCamera camera(401, "Front Door Camera");

    // Display initial device information.
    cout << "===== INITIAL DEVICE STATUS =====" << endl;

    thermostat.displayThermostatInfo();
    camera.displayCameraInfo();

    // Turn on thermostat.
    cout << "\n===== ACTIVATING THERMOSTAT =====" << endl;

    thermostat.turnOn();

    // Configure thermostat.
    cout << "\n===== THERMOSTAT CONFIGURATION =====" << endl;

    thermostat.setTemperature(25.5);

    // Invalid temperature test.
    thermostat.setTemperature(65);

    // Configure camera and start recording (camera will turn on automatically).
    cout << "\n===== CAMERA CONFIGURATION & RECORDING =====" << endl;

    camera.setResolution("4K");
    camera.startRecording();

    // Display current device information.
    cout << "\n===== CURRENT DEVICE STATUS =====" << endl;

    thermostat.displayThermostatInfo();
    camera.displayCameraInfo();

    // Stop recording and turn off devices.
    cout << "\n===== SHUTTING DOWN DEVICES =====" << endl;

    camera.stopRecording();
    camera.turnOff();
    thermostat.turnOff();

    // Display final device information.
    cout << "\n===== FINAL DEVICE STATUS =====" << endl;

    thermostat.displayThermostatInfo();
    camera.displayCameraInfo();

    return 0;
}


