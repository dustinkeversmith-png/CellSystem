#pragma once
#include "ganglion/neurons/dendrite/dendrite.hpp"
#include "nerve/axon/axon.hpp"
#include "geometry/uv_coords.hpp"
#include <string>

#include "cell/cell.hpp"




class Neuron : Cell {

    // Contains perepheral and the axonic 
    Dendrite dendrite_{};
    Axon axon_{};

    // Shape size, and electrochemical properties cooresponding to the cell body is the soma, so the super is the soma

    // Contains nodes along its axon
    NodeOfRainver nodes[];


    // Keeping the neuron alive
    void use_energy()
    {

        
        



    }


    // Excitable
    void excite()
    {



    }

    // Receive
    void receive( Impulse impulses[] )
    {

    }

    // Conduct impulses
    void conduct ( Impulses impulses[] )
    {

    }

    // communicate with other cells via synapses
    void communicate ( Synapse* synapse )
    {
        Neurotransmitter mytransmission;
        synapse->gap.flood( mytransmission );

    }

    // Fires action potentials
    ActionPotential fire()
    {

    }

};