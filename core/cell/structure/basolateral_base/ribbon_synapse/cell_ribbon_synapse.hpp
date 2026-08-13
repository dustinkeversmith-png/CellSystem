class CellRibbonSynapse {
    
    void Trigger(); // Gets triggered by voltage gated channels opening and flooding the synaptic gap with neurotransmitters
    void Receive(void* stuff); // Receives some stuff from the channels

    void Send(void* stuff, void* destination); // Sends some stuff to some synaptic gap
};