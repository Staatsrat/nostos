#include <iostream>
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <unistd.h>

int post(const char* base_url_m, const char* firststuff) {
        const std::string baseURL = base_url_m;
        nlohmann::json newTodo = {
                {"com", firststuff},
                {"out", ""},
        };
        httplib::Client client(baseURL.c_str());
        auto res = client.Post("/create/", newTodo.dump(), "application/json");
        if (res && res->status == 201) {
        } else {
                if (res) {
                 }
        }
        return 0;
}
std::string get(const char* base_url_m){
        std::cout << std::unitbuf;
        const char* base_url = base_url_m;
        httplib::Client client(base_url);
        auto res = client.Get("/entries");
        if (res) {
        } else {
                return "error\n";
        }
        if (res->status == 200) {
                auto todos = nlohmann::json::parse(res->body);
                for (const auto& todo : todos) {
                        //std::cout << todo["com"];
                        return todos.back()["com"].get<std::string>();
                }
        }
        return "\n";
}
int main(){
        std::cout << "***\n";
        const char* base_url_m = "127.0.0.1:8000";
        //unice ID maybe with system Infos
        const char* firststuff = "0001";
        post(base_url_m, firststuff);
        std::string got_command = "";
        std::string command = "0001";
        while(true){
                std::string got_command = get(base_url_m);
                if(command != got_command){
                        std::cout << got_command << "\n";
                        command = got_command;
                } else {
                        ;
                }
                sleep(10);
        }
}
