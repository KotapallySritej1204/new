#include <iostream>
#include <vector>
#include<algorithm>
using namespace std;
class IObserver {
public:
    virtual void update(int temp) = 0;
};
class WeatherStation {
    int temperature;
    vector<IObserver*> observers;
public:
    void addObserver(IObserver* obs) {
        observers.push_back(obs);
    }
    void removeObserver(IObserver* obs) {
        observers.erase(remove(observers.begin(), observers.end(), obs), observers.end());
    }
    void setTemperature(int temp) {
        temperature = temp;
        notifyObservers();
    }
    void notifyObservers() {
        for (auto obs : observers)
            obs->update(temperature);
    }
};
class Display : public IObserver {
public:
    void update(int temp) override {
        cout << "Display updated: Temperature = " << temp << "°C" << endl;
    }
};
int main() {
    WeatherStation station;
    Display screen1, screen2;
    station.addObserver(&screen1);
    station.addObserver(&screen2);
    station.setTemperature(30); 
    station.setTemperature(35); 
    return 0;
}