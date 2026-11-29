/**
 * @file IRotationSink.h
 * @author Hoang Lam Pham
 *
 * Interface for a rotation sink
 * This includes Shape, Pulley, RocketLauncher
 */

#ifndef CANADIANEXPERIENCE_IROTATIONSINK_H
#define CANADIANEXPERIENCE_IROTATIONSINK_H

/**
 * Interface for a rotation sink
 * This includes Shape, Pulley, RocketLauncher
*/
class IRotationSink
{
public:
 /// Destructor
 virtual ~IRotationSink() {}

 /**
  * Rotate the sink
  * @param rotation Rotation in turns
 */
 virtual void Rotate(double rotation) = 0;
};

#endif //CANADIANEXPERIENCE_IROTATIONSINK_H