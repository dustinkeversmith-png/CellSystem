class VoltageGatedChannels {

    public:
    float voltage_threshold;
    // triggerable structures

    void Open();


    //void Flood(Ions ions)
    void Trigger();
    void Send(void* stuff, void* destination);



};