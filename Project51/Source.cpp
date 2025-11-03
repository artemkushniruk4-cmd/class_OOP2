#include <iostream>
#include <string>
using namespace std;

class Car {
private:
    string type;
    int passengers;

public:
    Car(string t = "coupe", int p = 0) : type(t), passengers(p) {}
    Car(const Car& other) {
        type = other.type;
        passengers = other.passengers;
    }

    string getType() const { return type; }
    int getPassengers() const { return passengers; }
    void setType(string t) { type = t; }
    void setPassengers(int p) { passengers = p; }

    friend ostream& operator<<(ostream& out, const Car& c) {
        out << "Car type: " << c.type << ", passengers: " << c.passengers;
        return out;
    }

    friend istream& operator>>(istream& in, Car& c) {
        cout << "Enter car type (coupe/sleeper/open): ";
        in >> c.type;
        cout << "Enter number of passengers: ";
        in >> c.passengers;
        return in;
    }
};

class Train {
private:
    static int trainCount;
    int number;
    string route;
    int numCars;
    Car* cars;

public:
    Train(string r = "Unnamed", int n = 0)
        : route(r), numCars(n) {
        number = ++trainCount;
        cars = (numCars > 0) ? new Car[numCars] : nullptr;
    }

    Train(const Train& other) {
        number = ++trainCount;
        route = other.route;
        numCars = other.numCars;
        cars = new Car[numCars];
        for (int i = 0; i < numCars; i++)
            cars[i] = other.cars[i];
    }

    ~Train() {
        delete[] cars;
    }

    Train& operator=(const Train& other) {
        if (this == &other) return *this;
        delete[] cars;
        route = other.route;
        numCars = other.numCars;
        cars = new Car[numCars];
        for (int i = 0; i < numCars; i++)
            cars[i] = other.cars[i];
        return *this;
    }

    Car& operator[](int index) {
        return cars[index];
    }

    void operator()(int index, string t, int p) {
        if (index >= 0 && index < numCars) {
            cars[index].setType(t);
            cars[index].setPassengers(p);
        }
    }

    int totalPassengers() const {
        int sum = 0;
        for (int i = 0; i < numCars; i++)
            sum += cars[i].getPassengers();
        return sum;
    }

    int minCarIndex() const {
        int minIdx = 0;
        for (int i = 1; i < numCars; i++)
            if (cars[i].getPassengers() < cars[minIdx].getPassengers())
                minIdx = i;
        return minIdx;
    }

    int maxCarIndex() const {
        int maxIdx = 0;
        for (int i = 1; i < numCars; i++)
            if (cars[i].getPassengers() > cars[maxIdx].getPassengers())
                maxIdx = i;
        return maxIdx;
    }

    friend ostream& operator<<(ostream& out, const Train& t) {
        out << "Train No. " << t.number << " (" << t.route << ")\n";
        out << "Number of cars: " << t.numCars << "\n";
        for (int i = 0; i < t.numCars; i++) {
            out << "  Car " << i + 1 << ": " << t.cars[i] << "\n";
        }
        out << "Total passengers: " << t.totalPassengers() << "\n";
        return out;
    }

    friend istream& operator>>(istream& in, Train& t) {
        cout << "Enter route name: ";
        in.ignore();
        getline(in, t.route);
        cout << "Enter number of cars: ";
        in >> t.numCars;
        delete[] t.cars;
        t.cars = new Car[t.numCars];
        for (int i = 0; i < t.numCars; i++) {
            cout << "Car " << i + 1 << ":\n";
            in >> t.cars[i];
        }
        return in;
    }

    static int getTrainCount() { return trainCount; }
};

int Train::trainCount = 0;

int main() {
    int n;
    cout << "Enter number of trains: ";
    cin >> n;

    Train* trains = new Train[n];
    for (int i = 0; i < n; i++) {
        cout << "\n=== Train " << i + 1 << " ===\n";
        cin >> trains[i];
    }

    for (int i = 0; i < n; i++) {
        cout << "\n" << trains[i];
    }

    int maxIdx = 0, minIdx = 0;
    for (int i = 1; i < n; i++) {
        if (trains[i].totalPassengers() > trains[maxIdx].totalPassengers())
            maxIdx = i;
        if (trains[i].totalPassengers() < trains[minIdx].totalPassengers())
            minIdx = i;
    }

    cout << "\nTrain with the most passengers:\n" << trains[maxIdx];
    cout << "\nTrain with the fewest passengers:\n" << trains[minIdx];

    delete[] trains;
    return 0;
}
