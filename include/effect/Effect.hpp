// placeholder saja
#ifndef EFFECT_HPP
#define EFFECT_HPP

#include <string>

class Unit;  // forward declaration

class Effect {
public:
    // ctor user‑defined
    Effect(const std::string& name,
           const std::string& description,
           int duration);

    // dtor virtual agar safe untuk subclass
    virtual ~Effect();

    // Apply dan remove efek ke Unit
    virtual void apply(Unit& target);
    virtual void remove(Unit& target);

    // Dipanggil tiap turn untuk update sisa durasi
    void tick();  

    // Accessors
    const std::string& getName() const;
    const std::string& getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;

    // Reset durasi (misal setelah battle selesai)
    void reset();

private:
    std::string name_;
    std::string description_;
    int duration_;
    int remainingDuration_;
};

#endif // EFFECT_HPP
