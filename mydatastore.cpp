#include "mydatastore.h"
#include <fstream>

MyDataStore:: MyDataStore(){}
MyDataStore::~MyDataStore(){
  for (unsigned int i = 0; i < allUsers.size(); i++){
    delete allUsers[i];
  }
  for (unsigned int i = 0; i < allProducts.size(); i++){
    delete allProducts[i];
  }
} 

/**
* Adds a product to the data store
*/
void MyDataStore::addProduct(Product* p) {
  allProducts.push_back(p);
  std::set<std:: string> keys= p->keywords();
  for(std:: string word : keys){
    easySearch[convToLower(word)].insert(p);
  }
}

/**
* Adds a user to the data store
*/
void MyDataStore::addUser(User* u) {
  //u->name = convToLower( u->name);
  allUsers.push_back(u);
}

/**
* Performs a search of products whose keywords match the given "terms"
*  type 0 = AND search (intersection of results for each term) while
*  type 1 = OR search (union of results for each term)
*/
std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type){
  std::set<Product*> results ;
  bool foundWord = false;
  // if(easySearch.empty()){
  //   std::vector<Product*> returnValue;
  //   returnValue.assign(results.begin(), results.end());
  //   returnValue.clear();
  //   return returnValue;
  // }
  results = easySearch[convToLower(terms[0])];

  if(type == 0){//AND, set intersection
    for(std::string words : terms){
      // set to lower 
      words = convToLower(words);
      // check if in  map, if so add to temp
      if(easySearch.find(words) != easySearch.end()){
        std::set<Product*> temp = easySearch[words];
        results = setIntersection(results, temp);
        foundWord = true;
      }
    }
  }

  else if(type == 1){//or, set union
    for(std::string words : terms){
      // set to lower 
      words = convToLower(words);
      // check if in  map, if so add to temp
      if(easySearch.find(words) != easySearch.end()){
        std::set<Product*> temp = easySearch[words];
        results = setUnion(results, temp);
        foundWord = true;
      }
    }
  }
  std::vector<Product*> returnValue;
  returnValue.assign(results.begin(), results.end());
  if(!foundWord){
    returnValue.clear();
  }
  
  
  return returnValue;
}

/**
* Reproduce the database file from the current Products and User values
*/
void MyDataStore::dump(std::ostream& ofile) {
  ofile << "<products>" << std::endl ;
  for(Product* p : allProducts){
      p->dump(ofile);
  }
  ofile << "</products>" << std::endl ;
  ofile << "<users>"<< std::endl ;
  for(User* u : allUsers){
      u->dump(ofile);
  }
  ofile << "</users>"<< std::endl ;

}


//add to cart, use a queue cause first in first out;
void MyDataStore::addToCart(std::string username, unsigned int index, std::vector<Product*> results){
  username = convToLower(username);
  bool userFound = false;
  //User* buyer = nullptr;
  //make sure user is valid
  for(User* u : allUsers){
    if(convToLower(u->getName()) == username){
      userFound = true;
      //buyer = u;
      break;
    }
  }
  // print invalid if not
  
  if(!userFound || index > results.size() || index < 1){
    std::cout << "Invalid request"<< std::endl ;
    return;
  }
  else{
    Product* addedItem= results[index-1];
    allCarts[username].push_back(addedItem);
  }


}

//look at cart with a number next to it print invalid username if username is invalid
void MyDataStore::viewCart(std::string username){
  username = convToLower(username);
  bool userFound = false;
  for(User* u : allUsers){
    if(convToLower(u->getName()) == username){
      userFound = true;
    }
  }
  if(!userFound){
    std::cout << "Invalid username"<<std::endl ;
    return;
  }
  else {
    int i = 1;
    for(Product* p : allCarts[username]){
      std::cout << i <<": " << p->displayString() << std::endl ;
      i++;
    }
  }
  }

//iterate trhough cart in FIFO, buy items users have enough funds f0r if not skip and buy next items
// reduce qty by 1 same with invalid username
void MyDataStore::buyCart(std::string username){
  // check for user
  bool userFound = false;
  User* buyer = nullptr;
  username = convToLower(username);
  for(User* u : allUsers){
    if(convToLower(u->getName()) == username){
      buyer = u;
      userFound = true;
    }
  }
  if(!userFound){
    std::cout << "Invalid username" << std::endl;
    return;
  }
  // find cart and make sure not empty 
  if(allCarts[username].empty()){
    return;
  }
  std::deque<Product*> failed ;
  // start buying items using pop front and charinging account if enoguh money
  while(!allCarts[username].empty()){
    Product* currentP = allCarts[username][0];
    if(currentP->getPrice() <= buyer->getBalance() && currentP->getQty() > 0 ){
      buyer->deductAmount(currentP->getPrice());
      currentP->subtractQty(1);
      allCarts[username].pop_front();
    }
    else{
      failed.push_back(currentP);
      allCarts[username].pop_front();
    }
    

  }
  allCarts[username] = failed;

}

//saves the database to filename should reflect updates 
void MyDataStore::quit(std::string filename){
  std::ofstream theFile(filename);
  dump(theFile);
}

