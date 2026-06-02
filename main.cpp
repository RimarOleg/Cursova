#include <iostream>
#include <vector>
#include <string>
#include <algorithm> 
#include <fstream>
#include <sstream>
#include <windows.h>
#include <iomanip>
#include <limits>
using namespace std;
enum Role{
    USER,
    ADMIN
};
struct UserAccount{
    string login;
    string password;
    Role role;
};
class Device{
protected:
    int id;
    string name;
    int year;
    string status;
    double price;
    int quantity;
    string category;
public:
    Device(int i, string n, int y, string s, double pr, int q, string cat) 
    : id(i), name(n), year(y), status(s), price(pr), quantity(q), category(cat){}
    virtual ~Device(){}
    virtual string getType() const= 0;
    virtual void edit()= 0;
    virtual string toFile() const= 0;
    int getId() const{return id;}
    string getName() const{return name;}
    int getYear() const{return year;}
    double getPrice() const{return price;}
    int getQuantity() const{return quantity;}
    string getCategory() const{return category;} 
    void setStatus(string s){status= s;}  
    void setName(string n){name= n;}
    void setYear(int y){year= y;}
    void setPrice(double p){price= p;}
    void setQuantity(int q){quantity= q;}
    void setCategory(string c){category= c;}   
    void decreaseQuantity(){
    if(quantity> 0) quantity--;}
    bool isAvailable() const{return quantity> 0;} 
    virtual void display(int nameWidth= 20) const{
    cout<<left<<setw(12)<<(getCategory()+":") <<"ID: "<< setw(4)<<id<<"Назва: "<<setw(nameWidth)<<name 
    <<"Рік: "<< setw(6)<<year<<"Ціна: "<<setw(6)<<price<<" грн, "<< "Кількість: "<<setw(4)<<quantity<<" Статус: "<< setw(8)<<status;}
};
class Computer:public Device{
protected:
    int ram;
public:
    Computer(int i, string n, int y, string s, double pr, int q, int r, string cat):Device(i, n, y, s, pr, q, cat), ram(r){}
    string getType() const override{return "Computer";}
    void edit() override{
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Нова назва: "; cin.ignore(); getline(cin, name);
        cout<<"Нова ціна: "; cin>>price;
        cout<<"Нова назва: "; getline(cin, name);
        cout<<"Новий рік: "; cin>>year;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Новий статус: "; cin.ignore(); getline(cin, status);
        cout<<"Нова ціна: "; cin>>price;
        cout<<"Нова кількість: "; cin>>quantity;
        cout<<"Новий RAM: "; cin>>ram;
    }
    string toFile() const override{
        return "1|"+to_string(id)+"|"+name+"|"+to_string(year)+"|"+status+"|"+to_string(price)+"|"+to_string(quantity)+"|"+to_string(ram)+"|"+category;
    }
    void display(int nameWidth= 20) const override{
        Device::display(nameWidth); 
        cout<<"RAM: "<<ram<<"GB"<<endl;
    }
    int getRam() const{return ram;} 
};
class Printer:public Device{
    int speed;
public:
    Printer(int i, string n, int y, string s, double pr, int q, int sp, string cat):Device(i, n, y, s, pr, q, cat), speed(sp){}
    string getType() const override{return "Printer";}
    void edit() override{
        cin.ignore();
        cout<<"Нова назва: "; getline(cin, name);
        cout<<"Новий рік: "; cin>>year;
        cout<<"Новий статус: "; cin.ignore(); getline(cin, status);
        cout<<"Нова ціна: "; cin>>price;
        cout<<"Нова кількість: "; cin>>quantity;
        cout<<"Нова швидкість: "; cin>>speed;
    }
    string toFile() const override{
        return "2|"+to_string(id)+"|"+name+"|"+to_string(year)+"|"+status+"|"+to_string(price)+"|"+to_string(quantity)+"|"+to_string(speed)+"|"+category;
    }
    void display(int nameWidth= 20) const override{
        Device::display(nameWidth); 
        cout<<"Швидкість: "<<speed<<" ppm"<<endl;
    }
};
class Phone:public Device{
    string os;
public:
    Phone(int i, string n, int y, string s, double pr, int q, string system, string cat):Device(i, n, y, s, pr, q, cat), os(system){}
    string getType() const override{return "Phone";}
    void edit() override{
        cin.ignore();
        cout<<"Нова назва: "; getline(cin, name);
        cout<<"Новий рік: "; cin>>year;
        cout<<"Новий статус: "; cin.ignore(); getline(cin, status);
        cout<<"Нова ціна: "; cin>>price;
        cout<<"Нова кількість: "; cin>>quantity;
        cout<<"Нова ОС: "; cin.ignore(); getline(cin, os);
    }
    string toFile() const override{
        return "3|"+to_string(id)+"|"+name+"|"+to_string(year)+"|"+status+"|"+to_string(price)+"|"+to_string(quantity)+"|"+os+"|"+category;
    }
    void display(int nameWidth= 20) const override{
        Device::display(nameWidth); 
        cout<<"OS: "<<os<<endl;
    }
};
class Laptop:public Computer{
    int batteryLife;
public:
    Laptop(int i, string n, int y, string s, double pr, int q, int r, int bat, string cat):Computer(i, n, y, s, pr, q, r, cat), batteryLife(bat){}
    string getType() const override{return "Laptop";}
    void edit() override{
    cin.ignore();
    cout<<"Нова назва: "; getline(cin, name);
    cout<<"Новий рік: "; cin>>year;
    cout<<"Новий статус: "; cin.ignore(); getline(cin, status);
    cout<<"Нова ціна: "; cin>>price;
    cout<<"Нова кількість: "; cin>>quantity;
    cout<<"Новий RAM: "; cin>>ram;
    cout<<"Нова батарея: "; cin>>batteryLife;
}
    string toFile() const override{
        return "4|"+to_string(id)+"|"+name+"|"+to_string(year)+"|"+status+"|"+to_string(price)+"|"+to_string(quantity)+"|"+to_string(ram)+"|"+to_string(batteryLife)+"|"+category;
    }
    void display(int nameWidth= 20) const override{
        Device::display(nameWidth); 
        cout<<"RAM: "<<ram<<"GB, Battery: "<<batteryLife<<"h"<<endl;
    }
};
class Monitor:public Device{
    string resolution;
public:
    Monitor(int i, string n, int y, string s, double pr, int q, string res, string cat):Device(i, n, y, s, pr, q, cat), resolution(res){}

    string getType() const override{return "Monitor";}
    void edit() override{
        cin.ignore();
        cout<<"Нова назва: "; getline(cin, name); 
        cout<<"Новий рік: "; cin>>year;
        cout<<"Новий статус: "; cin.ignore(); getline(cin, status);
        cout<<"Нова ціна: "; cin>>price;
        cout<<"Нова кількість: "; cin>>quantity;
        cout<<"Нова роздільність: "; cin.ignore(); getline(cin, resolution);
    }
    string toFile() const override{
        return "5|"+to_string(id)+"|"+name+"|"+to_string(year)+"|"+status+"|"+to_string(price)+"|"+to_string(quantity)+"|"+resolution+"|"+category;
    }
    void display(int nameWidth= 20) const override{
        Device::display(nameWidth); 
        cout<<"Res: "<<resolution<<endl;
    }
};
class Employee{
    string name;
    string position;
public:
    Employee(string n, string p): name(n), position(p){}
    void display(){
        cout<<"Співробітник: "<<name<<", Позиція: "<<position<<endl;
    }
};
class Repair{
    int deviceId;
    string date;
    double cost;
public:
    Repair(int id, string d, double c): deviceId(id), date(d), cost(c){}
    int getDeviceId(){return deviceId;}
    void display(){
        cout<<"Ремонт -> ID пристрою: "<<deviceId<<", Дата: "<<date<<", Ціна: "<<cost<<" грн"<<endl;}
};
class Category{
    int id;
    string name;
public:
    Category(int i, string n): id(i), name(n){}
    int getId() const{return id;}
    string getName() const{return name;}
    void setName(string n){name=n;}
    void display() const{ 
        cout<<id<<". "<<name<<endl; 
    }
};

class InventorySystem{
private:
    vector<Device*> devices;
    vector<Device*> cart;
    vector<Employee> employees;
    vector<Repair> repairs;
    vector<UserAccount> users;
    vector<Category> categories;
public:
    int getMaxNameWidth() const{
        size_t maxWidth= 10; 
        for(const auto& device: devices){
            if(device->getName().length()> maxWidth){
                maxWidth= device->getName().length();}}
        return static_cast<int>(maxWidth)+2; 
    }
    bool isCategoriesEmpty() const{return categories.empty();}
    string getCategoryNameById(int id) const{
        for(const auto& c: categories){
            if(c.getId()== id) return c.getName();}
        return "";
    }
    bool isCategoryNameExists(const string& name) const{
        for(const auto& c: categories){
            if(c.getName()== name){
                return true; }}
        return false; 
    }
    bool isIdExists(int id) const{
        for(const auto& d: devices){
            if(d->getId()== id) return true;}
        return false;
    }
    void addToCart(int id){
        for(auto d: devices) {
            if(d->getId()== id){
                cart.push_back(d); 
                saveCart(); 
                cout<<"Товар '"<<d->getName()<<"' додано до кошика!\n";
                return;}}
        cout<<"Пристрій з ID "<<id<<" не знайдено.\n";
    } 
    void checkout(){
        if(cart.empty()){
            cout<<"Кошик порожній!\n";
            return;}
        cout<<"Оформлення покупки...\n";
        for(auto item: cart){
            deleteDevice(item->getId(), ADMIN); }
        cart.clear(); 
        saveCart(); 
        cout<<"Дякуємо за покупку!\n";
    }
    void showCart(){
        if(cart.empty()){
            cout<<"[!] Ваш кошик порожній.\n";
            return;}
        cout<<"\n--- ВАШ КОШИК ---\n";
        size_t maxWidth= 10;
        for(const auto& device: cart){
            if(device->getName().length()> maxWidth){
                maxWidth= device->getName().length();}}
        int cartNameWidth= static_cast<int>(maxWidth)+2;
        for(const auto& device: cart){
            device->display(cartNameWidth);}
        cout<<"-----------------\n";
    }
    bool isCartEmpty(){
        return cart.empty();
    }
    void saveCart(){
        ofstream out("cart.txt");
        if(!out) return;
        for(auto d: cart){
            out<<d->getType()<<" "<<d->getId()<<endl;
        }
        out.close();
    }
    void loadCart(){
        ifstream in("cart.txt");
        if(!in) return;
        int type, id;
        while(in>>type>>id){
            for(auto d: devices){
                if(d->getId()== id){
                    cart.push_back(d);
                    break;}}
        }
        in.close();
    }
    bool isIdExists(int id){
        for(auto d: devices){
            if(d->getId()== id) return true;}
        return false;
    }
    string getCategoryNameById(int id){
        for(const auto& c: categories){
            if(c.getId()== id) return c.getName();}
        return ""; 
    }
    void addCategory(int id, const string& name, Role role){
        if(role!= ADMIN){
            cout<<"[Помилка] Недостатньо прав для створення категорії.\n";
            return;}
        if(isCategoryNameExists(name)){
            cout<<"[Помилка] Категорія \""<<name<<"\" не може бути додана, бо назва зайнята.\n";
            return;}
        Category newCategory(id, name); 
        categories.push_back(newCategory); 
        cout<<"[Успіх] Категорію \""<<name<<"\" із ID: "<<id<<" успішно додано!\n";
    }
    void editCategory(int id, string newName, Role role){
        if(role!= ADMIN) return;
        for(auto& c: categories){
            if(c.getId()== id){
                c.setName(newName);
                saveCategories();
                return;}}
        cout<<"Категорію не знайдено!\n";
    }
    void deleteCategory(int id, Role role){
        if(role!= ADMIN) return;
        for(auto it= categories.begin(); it!= categories.end();++it){
            if(it->getId()== id){
                for (auto d: devices){
                    if(d->getCategory()== it->getName()){
                        cout<<"Категорія не порожня! Видалення неможливе.\n"; 
                        return;}}
                categories.erase(it); 
                saveCategories(); 
                return;}}
    }
    void saveCategories(){
        ofstream file("categories.txt");
        for(const auto& c: categories){
            file<<c.getId()<<"|"<<c.getName()<<endl;}
        file.close();
    }
    void loadCategories(){
        ifstream file("categories.txt");
        if(!file) return;
        categories.clear();
        string line;
        while(getline(file, line)){
            size_t sep= line.find('|');
            if(sep!= string::npos){
                int id= stoi(line.substr(0, sep));
                string name= line.substr(sep+1);
                categories.push_back(Category(id, name));}
        }
    }
    void showCategories(){
        if(categories.empty()){
            cout<<"No categories.\n";
            return;}
        cout<<"\n===== CATEGORIES =====\n";
        for(auto c: categories){
            c.display();}
    }
    void showDevicesByCategory(){
        if(isCategoriesEmpty()){
            cout<<"[!] В системі ще немає жодної категорії.\n";
            return;}
        showCategories();
        cout<<"Введіть ID категорії для перегляду товарів: ";
        int catId;
        if(!(cin>>catId)){
            cin.clear();
            cin.ignore(10000, '\n');
            cout<<"[Помилка] Некоректне ID.\n";
            return;}
        string selectedCat= getCategoryNameById(catId);
        if(selectedCat== ""){
            cout<<"[Помилка] Категорії з таким ID не існує!\n";
            return;}
        cout<<"\n--- ТОВАРИ В КАТЕГОРІЇ \""<<selectedCat<<"\" ---\n";
        bool found= false;
        for(const auto& device: devices){
            if(device->getCategory()== selectedCat){ 
                device->display();
                found= true;}}
        if(!found){
            cout<<"У цій категорії поки що немає товарів.\n";}
        cout<<"---------------------------------------\n";
    }
    void addDevice(Device* d, Role role){
        if(role!= ADMIN){
            cout<<"Доступ заборонено! Лише адміністратор може додавати пристрої.\n";
            delete d;
            return;}
        if(isIdExists(d->getId())){
            cout<<"ID вже існує!\n";
            delete d;
            return;}
        devices.push_back(d);
        saveToFile();
        cout<<"Успішно додано.\n";
    }
    void showDevices(){
        if(devices.empty()){
            cout<<"[!] Список техніки порожній.\n";
            return;}
        int currentNameWidth= getMaxNameWidth(); 
        for(const auto& device: devices){
            device->display(currentNameWidth); }
    }
    void deleteDevice(int id, Role role){
        if(role!= ADMIN){
            cout<<"Доступ заборонено!\n";
            return;}
        for(int i=0; i<devices.size(); i++){
            if(devices[i]->getId()== id){
                delete devices[i];
                devices.erase(devices.begin()+i);
                saveToFile(); 
                cout<<"Device deleted.\n";
                return;}}
        cout<<"Пристрій не знайдено.\n";
    }
    void editDevice(int id, Role role){
        if(role!= ADMIN){
            cout<<"Доступ заборонено!\n";
            return;}
        for(auto d: devices){
            if(d->getId()== id){
                d->edit();
                saveToFile(); 
                cout<<"Оновлено успішно.\n";
                return;}}
        cout<<"Пристрій не знайдено.\n";
    }
    void searchByName(const string& nameField){
        bool found= false;
        int currentWidth= getMaxNameWidth(); 
        for(const auto& device: devices){
            if(device->getName().find(nameField)!= string::npos){
                device->display(currentWidth);
                found= true;}}
        if(!found) cout<<"[!] Товарів з такою назвою не знайдено.\n";
    }
    void searchById(int searchId){
        bool found= false;
        int currentWidth= getMaxNameWidth();
        for(const auto& device: devices){
            if(device->getId()== searchId){
                device->display(currentWidth);
                found= true;
                break;}}
        if(!found) cout<<"[!] Товар з ID "<<searchId<<" не знайдено.\n";
    }
    void addEmployee(Employee e, Role role){
        if(role!= ADMIN){
            cout<<"Доступ заборонено!\n";
            return;}
        employees.push_back(e);
        cout<<"Співробітник доданий.\n";
    }
    void showEmployees(){
        if(employees.empty()){
            cout<<"Співробітників у списку немає.\n";
            return;}
        for(auto e: employees) e.display();
    }
    void addRepair(Repair r, Role role){
        if(role!= ADMIN){
            cout<<"Доступ заборонено!\n";
            return;}
        if(!isIdExists(r.getDeviceId())){
            cout<<"Пристрій не знайдено. Ремонт скасовано.\n";
            return;}
        repairs.push_back(r);
        updateDeviceStatus(r.getDeviceId(), "ремонтували");
        saveToFile(); 
        cout<<"Додано ремонт і статус пристрою оновлено на відремонтовано.\n";
    }
    void updateDeviceStatus(int id, string newStatus){
        for(auto d: devices){
            if(d->getId()== id){
                d->setStatus(newStatus);
                return;}}
    }
    void showRepairs(){
        if(repairs.empty()){
            cout<<"Без історії ремонту.\n";
            return;}
        for(auto r: repairs) r.display();
    }
    void sortDevices(int sChoice){
        if(devices.empty()){
            cout<<"\n[Помилка] Техніка відсутня!\n";
            return;}
        if(sChoice== 1){
            sort(devices.begin(), devices.end(), [](Device* a, Device* b){
                return a->getName()< b->getName();
            });
            cout<<"\nВідсортовано за назвою (А-Я):\n";} 
        else if(sChoice== 2){
            sort(devices.begin(), devices.end(), [](Device* a, Device* b){
                return a->getYear() < b->getYear();
            });
            cout<<"\nВідсортовано за роком випуску:\n";} 
        else{
            cout<<"[!] Невірний вибір сортування.\n";
            return;}
        int currentWidth= getMaxNameWidth();
        for(const auto& device: devices){
            device->display(currentWidth);}
        cout<<"---------------------------------------\n";
    }
    void sortCategories(){
        if(categories.empty()){
            cout<<"\n[Помилка] Список категорій порожній. Спершу додайте категорії (через меню адміна)!\n";
            return;}
        sort(categories.begin(), categories.end(), [](const Category& a, const Category& b) {
            return a.getName() < b.getName();
        });
        cout<<"\nСписок категорій відсортовано за назвою (А-Я):\n";
        for(const auto& c: categories){
            c.display();}
        cout<<"---------------------------------------\n";
    }
    void sortByPrice(){
        if(devices.empty()){
            cout<<"\n[Помилка] Техніка відсутня!\n";
            return;}
        sort(devices.begin(), devices.end(), [](Device* a, Device* b){
            return a->getPrice() < b->getPrice();
        });
        cout<<"\nСписок техніки відсортовано за зростанням ціни:\n";
        int currentWidth= getMaxNameWidth();
        for(const auto& device: devices){
            device->display(currentWidth);}
        cout<<"---------------------------------------\n";
    }
    void saveToFile(){
        ofstream out("devices.txt");
        if(out){
            for(auto d:devices){
                out<<d->toFile()<<endl;
            }
            out.close();}
        saveCategories();
        cout<<"Дані успішно збережено.\n";
    }
    void loadFromFile(){
        ifstream in("devices.txt");
        if(!in) return;
        for(auto d: devices) delete d;
        devices.clear();
        string line;
        while (getline(in, line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string part;
            vector<string> p;
            while(getline(ss, part, '|')){
                p.push_back(part);
            }
            if(p.size()< 9) continue; 
            int type= stoi(p[0]);
            int id= stoi(p[1]);
            string name= p[2];
            int year= stoi(p[3]);
            string status= p[4];
            double price= stod(p[5]);
            int quantity= stoi(p[6]);
            string spec= p[7];
            string cat= p[8];
            if(type== 1) devices.push_back(new Computer(id, name, year, status, price, quantity, stoi(spec), cat));
            else if(type==2) devices.push_back(new Printer(id, name, year, status, price, quantity, stoi(spec), cat));
            else if(type==3) devices.push_back(new Phone(id, name, year, status, price, quantity, spec, cat));
            else if(type==4) devices.push_back(new Laptop(id, name, year, status, price, quantity, 8, stoi(spec), cat));
            else if(type==5) devices.push_back(new Monitor(id, name, year, status, price, quantity, spec, cat));
        }
    }
    void saveUsers(){
        ofstream out("users.txt");
        if(!out) return;
        for(int i= 0; i<users.size(); i++){
            out<<(i+1)<<" "<<users[i].login<<" "<<users[i].password<<" "<<(users[i].role== ADMIN?1: 0)<<endl;}
        out.close();
    }
    void loadUsers(){
        ifstream in("users.txt");
        users.clear(); 
        if(!in){
            UserAccount admin; 
            admin.login= "admin";
            admin.password= "1234";
            admin.role= ADMIN;
            users.push_back(admin);
            return;}
        string l, p;
        int r, id;
        while(in>>id>>l>>p>>r){
            UserAccount temp; 
            temp.login=l;
            temp.password=p;
            temp.role= (r== 1?ADMIN: USER);
            users.push_back(temp);}
        in.close();
    }
    void registerUser(){
        string newLogin, newPass;
        cout<<"\n[РЕЄСТРАЦІЯ] Створення нового користувача...\n";
        cout<<"Введіть логін: "; cin>>newLogin;
        cout<<"Введіть пароль: "; cin>>newPass;
        for(const auto& user: users){
            if(user.login== newLogin){
                cout<<"\n[ПОМИЛКА] Користувач з логіном '"<<newLogin<<"' вже існує!\n";
                return; }}
        UserAccount newUser; 
        newUser.login= newLogin;
        newUser.password= newPass;
        newUser.role= USER;
        users.push_back(newUser);
        saveUsers(); 
        cout<<"\n[УСПІХ] Користувача '"<<newLogin<<"' успішно додано!\n";
    }
    Role authenticate(){
        string l, p;
        cout<<"\n--- ВХІД ---\nЛогін: "; cin>>l;
        cout<<"Пароль: "; cin>>p;
        for(const auto& u: users){
            if(u.login== l && u.password== p){
                cout<<"Вхід успішний! Вітаємо, "<<u.login<<".\n";
                return u.role;}}
        cout<<"\n[ПОМИЛКА] Невірний логін або пароль!\n";
        return (Role)-1; 
    }
};
Role login(){
    string login, pass;
    cout<<"--- LOGIN SYSTEM ---\nLogin: "; cin>>login;
    cout<<"Пароль: "; cin>>pass;
    if(login=="admin" && pass=="1234"){
        cout<<"Режим адміністратора ввімкнено.\n"; 
        return ADMIN;}
    cout<<"Режим користувача ввімкнено.\n"; return USER;
}
void showMenu(Role role){
    cout<<"\n================ МЕНЮ ================\n";
    if(role==ADMIN){
        cout<< "\n==========================================\n";
        cout<< "           МЕНЮ АДМІНІСТРАТОРА            \n";
        cout<< "==========================================\n";
        cout<< "--- КАТЕГОРІЇ ---\n";
        cout<< "1. Додати категорію          | 6. ДОДАТИ НОВИЙ ТОВАР\n";
        cout<< "2. Редагувати назву          | 7. Редагувати пристрій\n";
        cout<< "3. Видалити категорію        | 8. Видалити пристрій\n"; 
        cout<< "4. Перегляд усіх категорій   | 9. Перегляд усієї техніки\n";
        cout<< "5. Товари однієї категорії";
        cout<< "\n--- ПЕРСОНАЛ ТА СЕРВІС ---\n";
        cout<< "10. Додати працівника        | 14. Пошук за назвою\n";
        cout<< "11. Додати запис ремонту     | 15. Сортування (А-Я/Рік)\n";
        cout<< "12. Список працівників       | 16. Пошук за ID\n";
        cout<< "13. Журнал ремонтів          | 17. СОРТУВАННЯ ЗА ЦІНОЮ\n";
        cout<< "\n--- СИСТЕМА ---\n";
        cout<< "18. ВИХІД З АКАУНТУ      | 0. ПОВНИЙ ВИХІД З ПРОГРАМИ\n";
        cout<< "==========================================\n";} 
        else{
        cout<< "1. Перегляд категорій\n";
        cout<< "2. Товари однієї категорії\n";
        cout<< "3. Перегляд техніки\n";
        cout<< "4. Пошук за назвою\n";
        cout<< "5. Пошук за ID\n";
        cout<< "6. Перегляд ремонту\n";
        cout<< "7. Додати товар у кошик\n"; 
        cout<< "8. Переглянути кошик та купівля\n";
        cout<< "9. Сортування категорій\n";
        cout<< "10. Сортування товару\n";
        cout<< "11. Вихід з акаунту\n";}
    cout<< "0. Вихід з системи\n";
    cout<< "======================================\n";
}
int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    InventorySystem system;
    system.loadFromFile();   
    system.loadCategories(); 
    system.loadUsers();      
    int mainChoice;
    do{
        cout<< "\n==================================\n";
        cout<< "         ГОЛОВНЕ МЕНЮ             \n";
        cout<< "==================================\n";
        cout<< "1 - Реєстрація\n";
        cout<< "2 - Вхід у систему\n";
        cout<< "3 - Повний вихід\n";
        cout<< "----------------------------------\n";
        cout<< "Ваш вибір: ";
        if(!(cin>>mainChoice)){
            cin.clear();
            cin.ignore(10000, '\n');
            cout<<"[Помилка] Будь ласка, введіть число (1-3).\n";
            continue;}
        if(mainChoice==1){
            system.registerUser();} 
        else if(mainChoice==2){
            Role role=system.authenticate(); 
            if((int)role== -1){
                cout<<"[Помилка] Невірний логін або пароль.\n";
                continue; 
            }
            int choice;
            bool loggedIn= true;
            do{
                showMenu(role);
                cout<<"Ваш вибір: ";
                if(!(cin>>choice)){
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout<<"[Помилка] Введіть число.\n";
                    continue;}
                if(choice==0){
                    loggedIn= false;
                    mainChoice= 3; 
                    break;}
                if(role== ADMIN){
                    switch(choice){
                        case 1:{ 
                            int catId;
                            cout<<"Введіть унікальний ID для нової категорії: ";
                            if(!(cin>>catId)){
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout<<"[Помилка] ID має бути числом!\n";
                                break;}
                            if(system.getCategoryNameById(catId) !=""){
                                cout<<"[!] Категорія з таким ID вже існує!\n";
                                break;}
                            cin.ignore(10000, '\n');
                            string name; 
                            cout<<"Назва нової категорії: "; 
                            getline(cin, name);
                            size_t first= name.find_first_not_of(" \t");
                            if(first==string::npos){
                                cout<<"[Помилка] Назва категорії не може бути порожньою!\n";
                                break;}
                            size_t last=name.find_last_not_of(" \t");
                            name=name.substr(first, (last-first+1));
                            if(system.isCategoryNameExists(name)){
                                cout<<"[!] Категорія з назвою \""<<name<<"\" вже існує в системі!\n";
                                break;}
                            system.addCategory(catId, name, role);
                            break;}
                        case 2:{ 
                            int id; string newName;
                            cout<<"ID категорії для редагування: "; cin>>id;
                            cout<<"Нова назва: "; cin.ignore(); getline(cin, newName);
                            system.editCategory(id, newName, role); 
                            break;}
                        case 3:{
                            int id; cout<<"ID категорії для видалення: "; cin>>id;
                            system.deleteCategory(id, role); 
                            break;}
                        case 4: system.showCategories(); break; 
                        case 5: system.showDevicesByCategory(); break; 
                        case 6:{ 
                            if(system.isCategoriesEmpty()){
                                cout<<"[!] Спочатку додайте категорію!\n";
                                break;}
                            system.showCategories();
                            cout<<"Виберіть ID категорії: ";
                            int catId; cin>>catId;
                            string selectedCat=system.getCategoryNameById(catId);
                            if(selectedCat==""){
                                cout<<"[Помилка] Категорії не існує!\n";
                                break;}
                            int id, yr, qty; string nm, st; double pr;
                            cout<<"ID товару: "; cin>>id; 
                            if(system.isIdExists(id)){cout<<"[!] ID зайнято!\n"; break;}
                            cout<<"Model: "; cin.ignore(); getline(cin, nm);
                            cout<<"Рік випуску: "; cin>>yr; 
                            cout<<"Ціна: "; cin>>pr;
                            cout<<"Кількість: "; cin>>qty;
                            cout<<"Статус (новий/б/в/ремонт): "; cin.ignore(); getline(cin, st);
                            if(selectedCat=="Printer" || selectedCat=="Принтер"){
                                int spd; cout<<"Швидкість друку: "; cin>>spd;
                                system.addDevice(new Printer(id, nm, yr, st, pr, qty, spd, selectedCat), role);} 
                                else if(selectedCat=="Laptop" || selectedCat=="Ноутбук"){
                                int ram, bat; cout<<"RAM: "; cin>>ram; cout<<"Батарея: "; cin>>bat;
                                system.addDevice(new Laptop(id, nm, yr, st, pr, qty, ram, bat, selectedCat), role);} 
                                else if(selectedCat=="Monitor" || selectedCat=="Монітор"){
                                string res; cout<<"Роздільність: "; cin.ignore(); getline(cin, res);
                                system.addDevice(new Monitor(id, nm, yr, st, pr, qty, res, selectedCat), role);} 
                                else if(selectedCat=="Phone" || selectedCat=="Телефон"){
                                string os; cout<<"ОС: "; cin.ignore(); getline(cin, os);
                                system.addDevice(new Phone(id, nm, yr, st, pr, qty, os, selectedCat), role);} 
                                else{
                                int ram; cout<<"RAM: "; cin>>ram;
                                system.addDevice(new Computer(id, nm, yr, st, pr, qty, ram, selectedCat), role);}
                            cout<<"[Успіх] Товар додано успішно!\n";
                            break;}
                        case 7:{ 
                            int id; cout<<"ID для редагування: "; cin>>id;
                            system.editDevice(id, role);
                            break;}
                        case 8:{ 
                            int id; cout<<"ID для видалення: "; cin>>id;
                            system.deleteDevice(id, role);
                            break;}
                        case 9: system.showDevices(); break; 
                        case 10:{ 
                            string nm, pos; cout<<"Ім'я працівника: "; cin.ignore(); getline(cin, nm);
                            cout<<"Посада: "; getline(cin, pos);
                            system.addEmployee(Employee(nm, pos), role);
                            break;}
                        case 11:{ 
                            int id; string d; double c;
                            cout<<"ID техніки: "; cin>>id; cout<<"Дата ремонту: "; cin>>d;
                            cout<<"Вартість: "; cin>>c;
                            system.addRepair(Repair(id, d, c), role);
                            break;}
                        case 12: system.showEmployees(); break; 
                        case 13: system.showRepairs(); break; 
                        case 14:{ 
                            string nm; cout<<"Введіть назву техніки: "; cin.ignore(); getline(cin, nm);
                            system.searchByName(nm);
                            break;}
                        case 15:{ 
                            int s; cout<<"1 - За назвою, 2 - За роком: "; cin>>s;
                            system.sortDevices(s);
                            break;}
                        case 16:{ 
                            int id; cout<<"Введіть ID: "; cin>>id;
                            system.searchById(id);
                            break;}
                        case 17: system.sortByPrice(); break; 
                        case 18: loggedIn= false; break; 
                        default: cout<<"[!] Невірний пункт меню.\n"; break;
                    }
                }
                else{
                    switch (choice){
                        case 1: system.showCategories(); break; 
                        case 2: system.showDevicesByCategory(); break; 
                        case 3: system.showDevices(); break; 
                        case 4:{ 
                            string nm; cout<<"Введіть назву: "; cin.ignore(); getline(cin, nm);
                            system.searchByName(nm);
                            break;}
                        case 5:{ 
                            int id; cout << "Введіть ID: "; cin >> id;
                            system.searchById(id);
                            break;}
                        case 6: system.showRepairs(); break; 
                        case 7:{ 
                            int id; cout<<"Введіть ID товару для кошика: "; cin>>id;
                            system.addToCart(id);
                            break;}
                        case 8:{ 
                            system.showCart(); 
                            if(!system.isCartEmpty()){
                                char conf; cout<<"Бажаєте оформити купівлю? (y/n): "; cin>>conf;
                                if(conf=='y' || conf=='Y') system.checkout();}
                            break;}
                        case 9:{ 
                            system.sortCategories(); 
                            break;}
                        case 10:{ 
                            int s; cout<<"1 - Сортувати за назвою, 2 - За роком випуску: "; cin>>s;
                            system.sortDevices(s);
                            break;}
                        case 11: loggedIn=false; break; 
                        default: cout<<"[!] Невірний пункт меню.\n"; break;
                    }
                }
                system.saveToFile();
            } while(loggedIn);
        }
    } while(mainChoice!=3);
    system.saveToFile(); 
    system.saveUsers(); 
    system.saveCategories(); 
    cout<<"\n[Успіх] Дані збережені. До зустрічі!\n";
    return 0;
}