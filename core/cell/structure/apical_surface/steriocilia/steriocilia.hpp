#include "METChannel/met_channel.hpp"


class Steriocilia {


    public:

    void setHeight(float height)
    {
        //Sets the hair height
    }

    void setStiffness(float stiffness)
    {
        //Sets the hair stiffness
    }

    void setPosition(float u, float v)
    {
        //Sets the hair position
    }

    void attach( TipLink tip_link )
    {
        //Attaches a tip link to the steriocilia
    }

    


};

class SteriociliaPatch {




    // TipLinks
    public:

    void attach( Steriocilia cilia )
    {
        //Attaches a tip link to the steriocilia
    }

    void Bend();

};