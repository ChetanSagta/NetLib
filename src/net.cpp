#include "net.h" 	

int main(){

  HttpRequest httpRequest;
  httpRequest.create_request("https://www.google.com", RequestMethods::GET);
  httpRequest.handle_request();

  struct memory response = httpRequest.read_response();

  std::cout << "Response Size: " << response.size << std::endl;
  std::cout<<"Response Data: "<<response.response<<std::endl;  
  return 0;
}
