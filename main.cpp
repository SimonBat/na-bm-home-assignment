#include <iostream>

#include "Drivers/I2c/I2cDriver.hpp"
#include "BatteryGaugeApp/BatteryGaugeApp.hpp"

int main()
{
    // I2C driver instance for I2C peripheral 1 provided by the assignment.
    I2cDriver i2c1(I2cDriver::Id::id1);
    // I2C driver instance for I2C peripheral 2 provided by the assignment.
    I2cDriver i2c2(I2cDriver::Id::id2);

    std::cout << "Battery gauge demo started." << '\n';

    // Create example application object and inject I2C driver instances.
    battery_gauge_app::BatteryGaugeApp batteryGaugeApp{i2c1, i2c2};

    // Execute example battery gauge initialization and read operations.
    batteryGaugeApp.execute();

    return 0;
}
