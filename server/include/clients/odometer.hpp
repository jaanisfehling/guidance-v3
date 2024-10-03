#ifndef ODOMETER_HPP
#define ODOMETER_HPP

class Odometer {
  private:
    float diameter_in_mm;
    int pulses_per_revolution;
    int fd;

  public:
    Odometer(float diameter_in_mm, int pulses_per_revolution);
    ~Odometer();

    int total_steps();
    float total_distance();                       // in m
    float distance_since(int total_steps_before); // in m
};

#endif