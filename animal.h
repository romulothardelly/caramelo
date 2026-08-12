#ifndef ANIMAL_H
#define ANIMAL_H

#include <Arduino.h>

enum class AnimalType
{
    Dragao,
    Cachorro,
    Dinossauro
};

constexpr const char* AnimalNames[] =
{
    "Dragao",
    "Cachorro",
    "Dinossauro"
};

class Animal{
  private:
    char name[20];
    AnimalType type;
    uint8_t age = 0;
    uint8_t happiness=255;
    uint8_t food=255;
    uint8_t energy=255;
    uint8_t happinessrate=1;
    uint8_t foodrate=1;
    uint8_t energyrate=1;
    
  
  public:
    Animal( const char* n){
      snprintf(name, sizeof(name), "%s", n);
    }
    const char* gettype(){
      return AnimalNames[static_cast<uint8_t>(type)];
    }
    uint8_t getage(){
      return age;
    }
    uint8_t gethappiness(){
      return happiness;
    }
    uint8_t getfood(){
      return food;
    }
    uint8_t getenergy(){
      return energy;
    }
    const char* getname() const {
      return name;
    }



};
#endif