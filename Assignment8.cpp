#include <iostream>
#include <string>

using namespace std;
const int SIZE = 5;
struct f_order {
    int o_id;
    string item_names;    
    string cus_names;    
};

class c_queue {	
private:
	
    f_order queue[SIZE];  
    int f;    
    int r;
public:
    c_queue() {
        f = -1;
        r = -1;
    }   
    void enqueue(f_order f_order) {
    	
        if ((f == 0 && r == SIZE - 1) || ((r + 1) % SIZE == f)) {
        	
            cout << "Queue is Full – Cannot add new f_order" << endl;
            return;            
        }

        if (f == -1) {   	
            f = 0;    
            r = 0;
        } else {
            r = (r + 1) % SIZE;
            
        }

        queue[r] = f_order;
        
        cout << "f_order added successfully" << endl;
    } 
    f_order dequeue() {
        f_order emptyf_order = {-1, "", ""};

        if (f == -1) {
            cout << "Queue is Empty – No f_orders to process" << endl;        
            return emptyf_order;
        }

        f_order f_order = queue[f];

        if (f == r) {
            f = -1;
            r = -1;
        } else {
            f = (f + 1) % SIZE;
        }

        cout << "Processing f_order ID: " << f_order.o_id << endl;
        
        return f_order;
    }

   
    void display() {
        if (f == -1) {
            cout << "Queue is Empty – No f_orders" << endl;            
            return;
        }

        cout << "Current f_orders in Queue:" << endl;
        int i = f;
        
        while (true) {
            cout << "f_order ID: " << queue[i].o_id
            
                 << ", Customer: " << queue[i].cus_names
                 
                 << ", item_names: " << queue[i].item_names << endl;                 
            if (i == r)
                break;
            i = (i + 1) % SIZE;
        }
    }
   
    void trackf_order(int o_id) {
        if (f == -1) {
            cout << "Queue is Empty – No f_orders to track" << endl;
            return;
        }

        int i = f;
        while (true) {
            if (queue[i].o_id == o_id) {
                cout << "f_order Found – Customer: " << queue[i].cus_names << endl;
                return;
            }
            if (i == r)
                break;
            i = (i + 1) % SIZE;
        }
        cout << "f_order ID not found in queue" << endl;
    }
};


int main() {
    c_queue cq;
   
    cq.enqueue({101, "Burger, Fries, Drink", "Rahul Sharma"});
    
    cq.enqueue({102, "Chicken Sandwich, Salad, Drink", "Priya Patel"});
    
    cq.enqueue({103, "Pizza, Wings, Drink", "Aarav Gupta"});
    
    cq.display();

    cq.dequeue();

    cq.display();

    cq.trackf_order(102);  
    cq.trackf_order(103); 
    return 0;
}
