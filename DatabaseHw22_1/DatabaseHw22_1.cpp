#include <iostream>
#include"SQL/sqlite3.h"
#include<string>
#include <vector>

class Factory {
private:
    int nOfWheels;
    std::string colour;
public:
    explicit Factory(int nOfWheels, std::string colour) {
        this->nOfWheels = nOfWheels;
        this->colour = colour;
    }
    ~Factory(){}
    virtual void write_into_table(sqlite3* db) = 0;
    int get_nOfWheels() {
        return nOfWheels;
    }
    std::string get_colour() {
        return colour;
    }
    void set_nOfWheels(int nOfWheels) {
        this->nOfWheels = nOfWheels;
    }
    void set_colour(std::string colour) {
        this->colour = colour;
    }

};

class Car : public Factory {
private:
    int nOfWheels;
    std::string colour;
public:
    explicit Car(sqlite3* db, std::string colour, int nOfWheels = 4) : Factory(nOfWheels, colour) {
        this->nOfWheels = nOfWheels;
        this->colour = colour;
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "CREATE TABLE IF NOT EXISTS CARS("
                "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,"
                "COLOUR NVARCHAR(50) CHECK(COLOUR != '') NOT NULL,"
                "NoFwHEEL INT NOT NULL"
                ")";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "TABLE CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
    ~Car() {}
    void write_into_table(sqlite3* db) override {
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "INSERT INTO CARS(COLOUR, NoFwHEEL) VALUES('" + colour + "', '" + std::to_string(nOfWheels) + "')";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "CAR CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
};

class Velo : public Factory {
private:
    int nOfWheels;
    std::string colour;
    float speed;
public:
    explicit Velo(sqlite3* db, std::string colour, float speed,  int nOfWheels = 2) : Factory(nOfWheels, colour) {
        this->nOfWheels = nOfWheels;
        this->colour = colour;
        this->speed = speed;
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "CREATE TABLE IF NOT EXISTS VELOS("
                "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,"
                "COLOUR NVARCHAR(50) CHECK(COLOUR != '') NOT NULL,"
                "NoFwHEEL INT NOT NULL,"
                "SPEED DECIMAL(10,2) NOT NULL"
                ")";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "TABLE CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
    ~Velo() {}
    void write_into_table(sqlite3* db) override {
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "INSERT INTO VELOS(COLOUR, NoFwHEEL, SPEED) VALUES('" + colour + "', '" + std::to_string(nOfWheels) + "', '"+ std::to_string(speed) +"')";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "VELO CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
    float get_speed() {
        return speed;
    }
    void set_speed(float speed) {
        this->speed = speed;
    }
};

class Moto : public Factory {
private:
    int nOfWheels;
    std::string colour;
    float speed;
    std::string model;
public:
    explicit Moto(sqlite3* db, std::string colour, float speed, std::string model, int nOfWheels = 2) : Factory(nOfWheels, colour) {
        this->nOfWheels = nOfWheels;
        this->colour = colour;
        this->speed = speed;
        this->model = model;
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "CREATE TABLE IF NOT EXISTS MOTOS("
                "ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,"
                "COLOUR NVARCHAR(50) CHECK(COLOUR != '') NOT NULL,"
                "NoFwHEEL INT NOT NULL,"
                "SPEED DECIMAL(10,2) NOT NULL,"
                "MODEL NVARCHAR(50) CHECK(MODEL != '') NOT NULL"
                ")";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "TABLE CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
    ~Moto() {}
    void write_into_table(sqlite3* db) override {
        if (sqlite3_open("test.db", &db) == SQLITE_OK) {
            std::string reqest = "INSERT INTO MOTOS(COLOUR, NoFwHEEL, SPEED, MODEL) VALUES('" + colour + "', '" + std::to_string(nOfWheels) + "', '" + std::to_string(speed) + "', '" + model + "')";
            if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
                std::cout << "MOTO CREATED\n";
            }
            else
            {
                std::cout << "ERROR\n";
            }
        }
    }
    float get_speed() {
        return speed;
    }
    void set_speed(float speed) {
        this->speed = speed;
    }
    std::string get_model() {
        return model;
    }
    void set_model(std::string model) {
        this->model = model;
    }
};

int main()
{
    sqlite3* db;
    if (sqlite3_open("test.db", &db) == SQLITE_OK) {
        std::cout << "OK\n";
    }
    else
    {
        std::cout << "ERROR\n";
    }

    std::string reqest1 = "DROP TABLE CARS";
    sqlite3_exec(db, reqest1.c_str(), nullptr, nullptr, nullptr);
    reqest1 = "DROP TABLE VELOS";
    sqlite3_exec(db, reqest1.c_str(), nullptr, nullptr, nullptr);
    reqest1 = "DROP TABLE MOTOS";
    sqlite3_exec(db, reqest1.c_str(), nullptr, nullptr, nullptr);
    sqlite3_close(db);
    std::vector<Factory*> vect;
    Factory* f1 = new Car(db, "green");
    Factory* f2 = new Velo(db, "black", 100.0);
    Factory* f3 = new Moto(db, "black", 100.0, "Model");
    vect.push_back(f1);
    vect.push_back(f2);
    vect.push_back(f3);
    for (Factory* f : vect) {
        f->write_into_table(db);
    }
}
