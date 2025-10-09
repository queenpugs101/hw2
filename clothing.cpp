#include "product.h"
#include <iomanip>
#include "clothing.h"
#include "util.h"

Clothing::Clothing(const std::string category,const std::string name, double price, int qty, const std::string size, const std:: string brand ): Product(category,name, price, qty)
{
  size_=size;
  brand_ =brand;
}

Clothing::~Clothing(){

}

/**
     * Returns the appropriate keywords that this product should be associated with
     */
std::set<std::string> Clothing::keywords() const 
{
  std::set<std::string> keyword;
  std::set<std::string> holder = parseStringToWords(name_);
  keyword.insert(holder.begin(), holder.end());
  holder = parseStringToWords(brand_);
  keyword.insert(holder.begin(), holder.end());
  return keyword;
}

    /**
     * Allows for a more detailed search beyond simple keywords
     */
bool  Clothing::isMatch(std::vector<std::string>& searchTerms) const 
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
std::string  Clothing::displayString() const 
{
  std:: string output =  name_ + "\nSize: " + size_ + " Brand: " +  brand_ + "\n" + std::to_string(price_) + " " + std::to_string(qty_) + " left." ;
  return output;
}

    /**
     * Outputs the product info in the database format
     */
void  Clothing::dump(std::ostream& os) const {
  os << std::fixed << std::setprecision(2);
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << size_ << "\n" << brand_ << "\n";


}
