#include "product.h"
#include <iomanip>
#include "movie.h"
#include "util.h"

 Movie::Movie(const std::string category,const std::string name, double price, int qty, const std::string genre, const std:: string rating ): Product(category,name, price, qty)
{
  genre_= genre;
  rating_ =rating;
}

Movie::~Movie(){

}

/**
     * Returns the appropriate keywords that this product should be associated with
     */
std::set<std::string> Movie::keywords() const 
{
  std::set<std::string> keyword ;
  keyword.insert(genre_);
  std::set<std::string> holder = parseStringToWords(name_);
  keyword.insert(holder.begin(), holder.end());

  return keyword;
}

    /**
     * Allows for a more detailed search beyond simple keywords
     */
bool  Movie::isMatch(std::vector<std::string>& searchTerms) const 
{
  std::set<std::string> searchables = keywords();
  bool isTrue = false;
  for(std:: string item : searchTerms){
    if (searchables.find(item) != searchables.end() ){
      isTrue = true;
    }
  }
  return isTrue;

}

    /**
     * Returns a string to display the product info for hits of the search
     */
std::string  Movie::displayString() const 
{
  
  std:: string output =  name_ + "\nGenre: " + genre_ + " Rating: " + rating_ + "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left." ;
  return output;
}

    /**
     * Outputs the product info in the database format
     */
void  Movie::dump(std::ostream& os) const {
  os << std::fixed << std::setprecision(2);
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << genre_ << "\n"<< rating_  << "\n";
}
