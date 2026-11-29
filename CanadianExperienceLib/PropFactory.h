/**
 * @file PropFactory.h
 * @author Hoang Lam Pham
 *
 * Factory class to create Prop.
 * Prop is an actor so it uses the same test as other actors.
 */

#ifndef CANADIANEXPERIENCE_PROP_H
#define CANADIANEXPERIENCE_PROP_H


class Actor;

/**
 * Factory class to create Sparty
 * Prop is an actor so it uses the same test as other actors.
 */
class PropFactory
{
private:

public:
    std::shared_ptr<Actor> Create(std::wstring imagesDir);
};


#endif //CANADIANEXPERIENCE_PROP_H