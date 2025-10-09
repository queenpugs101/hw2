#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include "datastore.h"
#include "util.h"
//#include "amazon.cpp"
#include <map>
#include <deque>
#include <fstream>

class MyDataStore: public DataStore {
public:
      MyDataStore();
     ~MyDataStore() ;

    /**
     * Adds a product to the data store
     */
    void addProduct(Product* p) override;

    /**
     * Adds a user to the data store
     */
     void addUser(User* u) override;

    /**
     * Performs a search of products whose keywords match the given "terms"
     *  type 0 = AND search (intersection of results for each term) while
     *  type 1 = OR search (union of results for each term)
     */
     std::vector<Product*> search(std::vector<std::string>& terms, int type) override;

    /**
     * Reproduce the database file from the current Products and User values
     */
     void dump(std::ostream& ofile) override;

    // uses displaceProducts from amazon.cpp 
     void hits();

    //add to cart, use a queue cause first in first out;
    void addToCart(std::string username, unsigned int index, std::vector<Product*> results);

    //look at cart with a number next to it print invalid username if username is invalid
    void viewCart(std::string username);

    //iterate trhough cart in FIFO, buy items users have enough funds fpr if not skip and buy next items
    // reduce qty by 1 same with invalid username
    void buyCart(std::string username);

    //saves the database to filename should reflect upadtes 
    void quit(std::string filename);

  //helper function
  void setKeywords();

  private:
  std::vector<User*> allUsers;
  std::vector<Product*> allProducts;
  //std::map<std:: string,User*> allCarts2;
  std::map<std::string, std::set<Product*> > easySearch;
  std::map<std:: string, std::deque<Product*>> allCarts;


};

#endif


