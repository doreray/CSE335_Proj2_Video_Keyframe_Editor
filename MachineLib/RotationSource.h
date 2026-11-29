/**
 * @file RotationSource.h
 * @author Hoang Lam Pham
 *
 * A source of rotation that drives one sink
 */

#ifndef CANADIANEXPERIENCE_ROTATIONSOURCE_H
#define CANADIANEXPERIENCE_ROTATIONSOURCE_H

class IRotationSink;
/**
 * A source of rotation that drives one sink
 */
class RotationSource
{
private:
    /// The current rotation in turns
    double mRotation = 0;

    /// Sink that is rotated by this source
    std::vector<IRotationSink*> mSinks;

public:
    /// Constructor
    RotationSource() = default;

    /// Copy constructor (disabled)
    RotationSource(const RotationSource &) = delete;

    /// Assignment operator
    void operator=(const RotationSource &) = delete;

    void Rotate(double rotation);

    /**
     * Set the sink for this source
     * @param sink The sink to add
     */
    void AddSink(IRotationSink* sink) { mSinks.push_back(sink); }
};


#endif //CANADIANEXPERIENCE_ROTATIONSOURCE_H