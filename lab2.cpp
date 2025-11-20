#include <iostream>
#include <iomanip>

using namespace std;


class Car {
public:
    Car(double mass,
        double v_max_kmh,
        double k_throttle,
        double c_roll,
        double c_drag,
        double k_brake)
        : m_(mass),
//zmiana
Vmax_(v_max_kmh / 3.6),    
k_throttle_(k_throttle),
c_roll_(c_roll),
c_drag_(c_drag),
k_brake_(k_brake),
x_(0.0),
v_(0.0)

{}

//  aktualizacja stanu pojazdu
    
void update(double throttle, double brake, double dt) {
throttle = clamp01(throttle);
brake    = clamp01(brake);

// Siły
double F_eng   = k_throttle_ * throttle;  
double F_roll  = c_roll_;                
double F_drag  = c_drag_ * v_ * v_;       
double F_brake = k_brake_ * brake;     
// Suma sił 
double F = F_eng - F_roll - F_drag - F_brake;

// przyspieszenie
double a = F / m_;

v_ += a * dt;

if (v_ < 0.0) {
v_ = 0.0; 
}
if (v_ > Vmax_) {
v_ = Vmax_; 
 }
x_ += v_ * dt;
  }

double getPosition() const {
return x_;
  }

    // prędkość w m/s
double getSpeedMs() const {
return v_;
  }

    // prędkość w km/h
double getSpeedKmh() const {
return v_ * 3.6;
  }

private:
static double clamp01(double u) {
if (u < 0.0) return 0.0;
if (u > 1.0) return 1.0;
return u;
  }

double m_;           // masa 
double Vmax_;        // maksymalna prędkość 
double k_throttle_;  // siła napędu dla pełnego gazu 
double c_roll_;      // opór toczenia 
double c_drag_;      // współczynnik oporu powietrza 
double k_brake_;     // siła hamowania dla pełnego hamulca 

double x_;           // pozycja 
double v_;           // prędkość 
};

int main() {
  
const double mass        = 1300.0;  
const double Vmax_kmh    = 120.0;   
const double k_throttle  = 3500.0;  
const double c_roll      = 150.0;   
const double c_drag      = 0.9;     
const double k_brake     = 9000.0;  

Car car(mass, Vmax_kmh, k_throttle, c_roll, c_drag, k_brake);

cout << fixed;

cout << "Podawaj kolejne kroki w formacie:\n"
              << "dt[s] throttle[0..1] brake[0..1]\n"
              << "np.: 0.1 1.0 0.0  (pelny gaz, bez hamulca przez 0.1 s)\n"
              << "Koniec danych: Ctrl+D (Linux/macOS) lub Ctrl+Z (Windows).\n\n";

    double dt, throttle, brake;
    double t = 0.0; // czas symulacji

    while ( cin >> dt >> throttle >> brake) {
        car.update(throttle, brake, dt);
        t += dt;

cout << "t = " << setprecision(2) << t << " s, "
 << "x = " << setprecision(2) << car.getPosition() << " m, "
 << "v = " << setprecision(1) << car.getSpeedKmh() << " km/h"
                  << '\n';
    }

    return 0;
}
