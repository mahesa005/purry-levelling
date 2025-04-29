<<<<<<< HEAD
#ifndef RNG_HPP
#define RNG_HPP

#include <random>

inline float randomFloat01() {
    static std::random_device rd; // Random device for seeding
    static std::mt19937 gen(rd()); // Mersenne Twister generator
    static std::uniform_real_distribution<float> dist(0.0f, 1.0f); // Uniform distribution [0.0, 1.0)
    return dist(gen); // Generate and return a random float in the range [0.0, 1.0)
}
#endif

=======
#ifndef RNG_HPP
#define RNG_HPP

#include <random>

inline float randomFloat01() {
    static std::random_device rd; // Random device for seeding
    static std::mt19937 gen(rd()); // Mersenne Twister generator
    static std::uniform_real_distribution<float> dist(0.0f, 1.0f); // Uniform distribution [0.0, 1.0)
    return dist(gen); // Generate and return a random float in the range [0.0, 1.0)
}

int randomIntInRange(int min, int max)
{
    static std::random_device rd;                       // Random device untuk seed
    static std::mt19937 gen(rd());                      // Mersenne Twister engine
    std::uniform_int_distribution<> dist(min, max); // Uniform distribution untuk integer [min, max]
    return dist(gen);
}

#endif

>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
