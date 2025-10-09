#include "product.h"
#include <iomanip>
#include "book.h"
#include "util.h"

Book::Book(const std::string category,const std::string name, double price, int qty, const std::string ISBN, const std:: string author ): Product(category,name, price, qty)
{
  author_=author;
  ISBN_ =ISBN;
}

Book::~Book(){

}

/**
     * Returns the appropriate keywords that this product should be associated with
     */
std::set<std::string> Book::keywords() const 
{
  std::set<std::string> keyword ;
  keyword.insert(ISBN_);
  std::set<std::string> holder = parseStringToWords(name_);
  keyword.insert(holder.begin(), holder.end());
  holder = parseStringToWords(author_);
  keyword.insert(holder.begin(), holder.end());
  return keyword;
}

    /**
     * Allows for a more detailed search beyond simple keywords
     */
bool  Book::isMatch(std::vector<std::string>& searchTerms) const 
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
std::string  Book::displayString() const 
{
  
  std:: string output =  name_ + "\nAuthor: " + author_ + " ISBN: " + ISBN_ + "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left." ;
  return output;
}

    /**
     * Outputs the product info in the database format
     */
void  Book::dump(std::ostream& os) const {
  os << std::fixed << std::setprecision(2);
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << ISBN_ << "\n" << author_ << "\n";

}
