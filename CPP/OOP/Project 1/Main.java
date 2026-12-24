import java.util.*;

class SmartDevice {
    private int deviceID;

    protected String deviceName;
    protected boolean isOnline;

    protected static Scanner input = new Scanner(System.in);

    public SmartDevice(int deviceID, String deviceName) {
       setDeviceInfo(deviceID, deviceName);
       isOnline = false;
    }

    public void setDeviceInfo(int deviceID, String deviceName) {

        while (deviceID <= 0) {
            System.out.println("Device ID is invalid. Please re-enter a valid ID...");

            deviceID = input.nextInt();
        }

        this.deviceID = deviceID;
        this.deviceName = deviceName;

    }

    public void turnOn() {
        isOnline = true;
    }

    public void turnOff() {
        isOnline = false;
    }

    public void displayStatus() {
        System.out.println("Device ID:" + deviceID);

        System.out.println("Device Name: " + deviceName);

        System.out.println("Device Status: " + (isOnline ? "Online." : "Offline."));
    }

}

class Thermostat extends SmartDevice {
        private double currentTemperature;
        private double targetTemperature;
        
        public Thermostat(int deviceID, String deviceName) {
            super(deviceID, deviceName);
            currentTemperature = 22.0;
            targetTemperature = 22.0;
        }

        public void setTemperature(double temperature) {

            if (!isOnline) {
                System.out.println("Cannot set temperature.Thermostat is offline.");

                System.out.println("Thermostat is turning on automatically...");

                turnOn();
            }

            while (temperature < -20.0 || temperature > 50.0) {
                System.out.println("Temperature out of range. Please enter a valid temperature (-20 to 50 C): ");

                temperature = input.nextDouble();
            }

            targetTemperature = temperature;
            System.out.println("Target temperature set to " + targetTemperature + " C");

            if (currentTemperature < targetTemperature) {
                System.out.println("Heating process is starting...");
            }

            else if (currentTemperature > targetTemperature) {
                System.out.println("Cooling process is starting...");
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

        private void heatStep() {
            if (targetTemperature - currentTemperature < 1.0) {
                currentTemperature = targetTemperature;
            }

            else {
                currentTemperature += 1.0;
            }

            System.out.println("Temperature is " + currentTemperature + " C");

            if (currentTemperature == targetTemperature) {
                System.out.println("Heating process finished. Temperature is: " + currentTemperature);
            }
             

        }


        private void coolStep() {

            if (currentTemperature - targetTemperature < 1.0) {
                currentTemperature = targetTemperature;
            }

            else {
                currentTemperature -= 1.0;
            }

            System.out.println("Temperature is " + currentTemperature + " C");

            if (currentTemperature == targetTemperature) {
                System.out.println("Cooling process finished. Temperature is: " + currentTemperature);
            }

        }

        public void displayStatusInfo() {
            displayStatus();

            System.out.println("Current Temperature: " + currentTemperature);

            System.out.println("Target Temperature: " + targetTemperature);
        }
}

// TODO: Add SecurityCamera subclass.....

public class Main {
    public static void main(String[] args) {


      
    }
}
