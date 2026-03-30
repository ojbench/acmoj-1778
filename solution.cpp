#include <iostream>
#include <string>

#ifndef ROLE_HPP
#define ROLE_HPP

namespace final{

    class Fighter;
    class Protector;
    class Caster;

    //uncompleted, you should add code into this class
    class Base{
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        //WARNING: NO OTHER MEMBER VARIABLE IS ALLOWED TO BE ADDED HERE.
        std::string name;
        int health,attack;
        bool alive,defensive;
        //you only need to define aliveNumber here.
        static int aliveNumber;
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THIS CLASS(Base) CAN NOT BE INSTANTIATED（实例化）.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        //the function you need to implement or define is as follows.
        static int getAliveNumber() {
            return aliveNumber;
        }
        Base(const std::string& name, int health, int attack)
            : name(name), health(health), attack(attack), alive(true), defensive(false) {
            aliveNumber++;
        }

        virtual ~Base() {
            if (alive) {
                aliveNumber--;
            }
        }
        virtual void launch_attack(Base* target) = 0;
        virtual void defend(bool flag) = 0;

        bool isAlive(){
            return alive;
        }

        bool isDefensive(){
            return defensive;
        }
    };

    int Base::aliveNumber = 0;

    class Fighter:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Fighter (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = true;
                health += 3;
                attack += 2;
            } else {
                defensive = false;
            }
        }
    };

    class Protector:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Protector (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = true;
                health += 7;
                attack += 1;
            } else {
                defensive = false;
            }
        }
    };

    class Caster:public Base{
    public:
        //WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        //WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Caster (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = true;
                health += 5;
            } 
            else {
                defensive = false;
            }
        }
    };


    inline std::string getRoleName(Base* ptr) {//这里讲一下怎么判断
        if (dynamic_cast<Fighter*>(ptr)) return "Fighter";
        if (dynamic_cast<Protector*>(ptr)) return "Protector";
        if (dynamic_cast<Caster*>(ptr)) return "Caster";
        return "Unknown";
    }

    void Fighter::launch_attack(Base *target) {
        if (!target->isAlive()) return;
        
        int multiplier = 1;
        if (dynamic_cast<Caster*>(target)) multiplier = 2;

        if (!target->isDefensive()) {
            target->health -= this->attack * multiplier;
        } 
        else {
            int dmg = (this->attack * multiplier) - target->attack;
            if (dmg > 0) target->health -= dmg;
            
            this->health -= target->attack; 
        }

        if (target->health <= 0) {
            target->alive = false;
            aliveNumber--;
            std::cout << getRoleName(target) << " " << target->name << " is killed" << std::endl;
        }

        if (this->isAlive() && this->health <= 0) {
            this->alive = false;
            aliveNumber--;
            std::cout << "Fighter " << this->name << " is killed" << std::endl;
        }
    }

    void Protector::launch_attack(Base *target) {
        if (!target->isAlive()) return;
        
        int multiplier = 1;
        if (dynamic_cast<Fighter*>(target)) multiplier = 2;

        if (!target->isDefensive()) {
            target->health -= this->attack * multiplier;
        } 
        else {
            int dmg = (this->attack * multiplier) - target->attack;
            if (dmg > 0) target->health -= dmg;
            
            this->health -= target->attack;
        }

        if (target->health <= 0) {
            target->alive = false;
            aliveNumber--;
            std::cout << getRoleName(target) << " " << target->name << " is killed" << std::endl;
        }

        if (this->isAlive() && this->health <= 0) {
            this->alive = false;
            aliveNumber--;
            std::cout << "Protector " << this->name << " is killed" << std::endl;
        }
    }

    void Caster::launch_attack(Base *target) {
        if (!target->isAlive()) return;
        
        int multiplier = 1;
        if (dynamic_cast<Protector*>(target)) multiplier = 2;

        if (!target->isDefensive()) {
            target->health -= this->attack * multiplier;
        } 
        else {
            int dmg = (this->attack * multiplier) - target->attack;
            if (dmg > 0) target->health -= dmg;
            
        }

        if (target->health <= 0) {
            target->alive = false;
            aliveNumber--;
            std::cout << getRoleName(target) << " " << target->name << " is killed" << std::endl;
        }

        if (this->isAlive() && this->health <= 0) {
            this->alive = false;
            aliveNumber--;
            std::cout << "Caster " << this->name << " is killed" << std::endl; 
        }
    }
}
#endif //ROLE_HPP
