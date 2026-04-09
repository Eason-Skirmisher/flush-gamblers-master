#include "rule.hh"
#include <vector>
#include <string>

using namespace std

static int cardvalue(const Card&a)
{
    switch (a.getRank())
    {  
        case Card::Rank::Two: return 1; 
        case Card::Rank::Three: return 13; 
        case Card::Rank::Four:  return 2;
        case Card::Rank::Five:  return 3;
        case Card::Rank::Six:   return 4;
        case Card::Rank::Seven: return 5;
        case Card::Rank::Eight: return 6;
        case Card::Rank::Nine:  return 7;
        case Card::Rank::Ten:   return 8;
        case Card::Rank::Jack:  return 9;
        case Card::Rank::Queen: return 10;
        case Card::Rank::King:  return 11;
        case Card::Rank::Ace:   return 12;
        default: return 0;
    }
}
      
