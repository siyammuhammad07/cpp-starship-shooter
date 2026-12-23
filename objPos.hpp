#ifndef OBJPOS_HPP
#define OBJPOS_HPP

class objPos
{
    private:
        int x;
        int y;
        int symLength;  //not including null terminator      
        char* symbol;   //variable length symbol (is an array)

    public:

        // constructors 
        objPos();         
        objPos(int xPos, int yPos, int symLength, const char* sym);

        // Respect the rule of six / minimum four
        // [TODO] Implement the missing special member functions to meet the minimum four rule
        // -------------------------------------- 
        ~objPos();                  // destructor
        objPos(const objPos &other);    // copy constructor 
        objPos& operator=(const objPos &o);  // copy assignment operator 
        // ---------------------------------------


        // setters
        void setObjPos(objPos o);        
        void setObjPos(int xPos, int yPos, int symLength, const char* sym);  
        void setX(int xPos);
        void setY(int yPos);
        
        //getters 
        objPos getObjPos() const;
        int getX() const;
        int getY() const;
        char* getSymbol() const;
        int getSymLength() const;
        char* getSymbolIfPosEqual(const objPos* refPos) const;
        bool isPosEqual(const objPos* refPos) const;
};

#endif