//Group Title: Car Rental Management System
//Group No: 12
//Group Leader: Lim Xiao Jing 252DT251WV
//Group Member 1: Fan Boon Bin 252DT251SF
//Group Member 2: Kee Chuan En 252DT251BF

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cctype>
using namespace std;
class CarRental
{
    private:
    string registername, name, registerpassword, password, gender, inform, phone, email, license, carName;
    int age, car, rentdays, totalrentdays, latedays;
    int sagaQty;
	int personaQty;
	int x50Qty;
	int x70Qty;
    double priceperday, price, totalprice, lateprice, deposit;
    bool rented, returned;
    
    public:
    CarRental();
    void userregister();
    void login();
    void viewCars();
    void rentCar();
    void calculatePrice();
    void saveRental();
    void returnCar();
    void viewRental();
    void displayReceipt();
    void logout();
};

CarRental::CarRental()
{
	sagaQty=1;
	personaQty=30;
	x50Qty=40;
	x70Qty=50;
	rented=false;
	returned=false; 
	rentdays=0;
	totalrentdays=0;
	price=0;
	lateprice=0;
	deposit=0;
	totalprice=0;
}

//register a new user
void CarRental::userregister()
{
	string tempRegistername, tempRegisterpassword;
	
	cout<<setw(110)<<"============================================================"<<endl;
	cout<<setw(110)<<"                          Register                          "<<endl;
	cout<<setw(110)<<"============================================================"<<endl;
	cout<<setw(83)<<"Create your username: ";
	getline(cin, tempRegistername);
	cout<<setw(83)<<"Create your password: ";
	getline(cin, tempRegisterpassword);
	
	//convert username to uppercase (refer to the DigitalOcean website)
	for(int i=0; i<tempRegistername.length(); i++)
    {
        tempRegistername[i] = toupper(tempRegistername[i]);
    }
    registername=tempRegistername;
    registerpassword=tempRegisterpassword; 
    
	//save register username and password to file
	ofstream outRegister("userAccount.txt", ios::app);
	outRegister<<registername<<endl; 
	outRegister<<registerpassword<<endl; 
	outRegister.close();
	cout<<setw(100)<<"\033[32mRegistration successfully!\033[0m"<<endl;
}

//verify username and password
void CarRental::login()
{
	string tempName, tempPassword, nameinfile, passwordinfile;
	bool found=false;
	
	int enter=0;
	while(enter<3)
	{
		ifstream inRegister("userAccount.txt");
    	cout<<setw(110)<<"============================================================"<<endl;
		cout<<setw(110)<<"                THANK YOU For Choosing PROTON               "<<endl;
		cout<<setw(110)<<"============================================================"<<endl;
		cout<<setw(83)<<"Enter your name    : ";
		getline(cin, tempName);
		cout<<setw(83)<<"Enter your password: ";
		getline(cin, tempPassword);
		
		//convert entered username to uppercase (refer to the DigitalOcean website)
		for(int i=0; i<tempName.length(); i++)
        {
            tempName[i] = toupper(tempName[i]);
        }
        name=tempName;
        password=tempPassword; 
        
        //check username and password match with file record or not
        while(true) 
        {
        	if(!getline(inRegister, nameinfile))
        	{
        		break;
			}
        	if(!getline(inRegister, passwordinfile))
        	{
        		break;
			}
        	if(name==nameinfile && password==passwordinfile)
        	{
        		found=true;
        		break;
			}
		}
		inRegister.close();
		
		//confirm the user
		if(found)
		{
			cout<<setw(80)<<"\033[32mWelcome "<<tempName<<"!\033[0m"<<endl;
			cout<<setw(101)<<"\033[32mYou are successfully logged in!\033[0m"<<endl;
			return;
		}
		else
		{
			cout<<setw(110)<<"\033[31mInvalid username or password. Please try again!\033[0m"<<endl;
			enter++;
		}
	}
cout<<setw(112)<<"\033[33mYou have enter too many times. Thank you for coming!\033[0m";
exit(0);
}

//display all proton car and rental price
void CarRental::viewCars()
{
	cout<<"================================================================================"<<endl;	
	cout<<setw(55)<<"    All Type of Proton Car    "<<endl;
	cout<<"================================================================================"<<endl;
	cout<<left;
	cout<<setw(10)<<"No";
	cout<<setw(20)<<"Car Model";
	cout<<setw(30)<<"Price per Day";
	cout<<setw(40)<<"Quantity"<<endl;
	
	cout<<"--------------------------------------------------------------------------------"<<endl;
	
	cout<<setw(10)<<"1";
	cout<<setw(20)<<"Proton Saga";
	cout<<setw(30)<<"RM100";
	cout<<setw(40)<<sagaQty<<endl;
	
	cout<<setw(10)<<"2";
	cout<<setw(20)<<"Proton Persona";
	cout<<setw(30)<<"RM120";
	cout<<setw(40)<<personaQty<<endl;
	
	cout<<setw(10)<<"3";
	cout<<setw(20)<<"Proton X50";
	cout<<setw(30)<<"RM200";
	cout<<setw(40)<<x50Qty<<endl;
	
	cout<<setw(10)<<"4";
	cout<<setw(20)<<"Proton X70";
	cout<<setw(30)<<"RM250";
	cout<<setw(40)<<x70Qty<<endl;
	
	cout<<"================================================================================"<<endl;
}

//customer rent car
void CarRental::rentCar()
{
	bool setemail=false; 
	cin.ignore();
	cout<<"\nEnter Your Name           : ";
	getline(cin, name);
		//check customer age requirement
		do
		{
			cout<<"\nEnter Age                 : ";
			cin>>age;
			if(age<18)
			{
				cout<<"\033[33m\nSorry, your age doesn't fit to rent car!\033[0m"<<endl;
			}
		}while(age<18);
	{
		do
		{
			cout<<"\nEnter Gender [Male/Female]: ";
			cin>>gender;
			if(gender!="Male" && gender!="Female")
			{
				cout<<"\033[31m\nInvalid gender. Please try again!\033[0m"<<endl;
			}
		}while(gender!="Male" && gender!="Female");
		cout<<"\nEnter IC/Passport         : ";
		cin>>inform;
		cout<<"\nEnter Phone Number        : ";
		cin>>phone;
		//validation email include @ or not
		do
		{
			cout<<"\nEnter Email               : ";
			cin>>email;
			for(int i=0; i<email.length(); i++)
			{
				if(email[i]=='@')
				{
					setemail=true;
				}
			}
			if(!setemail)
			{
				cout<<"\033[31m\nInvalid email. Please set an email include @ \033[0m"<<endl;
			}
		}while(!setemail);
		cout<<"\nEnter Driving License     : ";
		cin>>license;
		do
		{
			cout<<"\nEnter Car choice [1/2/3/4]: ";
			cin>>car;
			//check user enter a number or not
		    if(cin.fail())
			{
				cin.clear();
				cin.ignore(1000, '\n');
				cout<<"\033[31m\nInvalid choice. Please enter a number!\033[0m"<<endl;
			}
			if(car<1 || car>4)
			{
				cout<<"\033[31m\nInvalid choice. Please try again!\033[0m"<<endl;
			}
		}while(car<1 || car>4);
		if(car==1)
		{
			if(sagaQty>0)
			{
				carName="Proton Saga";
				//reduce available quantity after customer succesfull rental
	        	sagaQty--;
			}
	    	else
	    	{
	    		cout<<"\033[33m\nProton Saga is not available. Sorry and come again next time. Thank you\033[0m"<<endl;
	    		return;
			}
		}
		else if(car==2)
		{
			if(personaQty>0)
			{
				carName="Proton Persona";
	        	personaQty--;
			}
	    	else
	    	{
	    		cout<<"\033[33m\nProton Persona is not available. Sorry and come again next time. Thank you\033[0m"<<endl;
	    		return;
			}
		}
		else if(car==3)
		{
			if(x50Qty>0)
			{
				carName="Proton X50";
	        	x50Qty--;
			}
	    	else
	    	{
	    		cout<<"\033[33m\nProton X50 is not available. Sorry and come again next time. Thank you\033[0m";
	    		return;
			}
		}
		else if(car==4)
		{
			if(x70Qty>0)
			{
				carName="Proton X70";
	        	x70Qty--;
			}
	    	else
	    	{
	    		cout<<"\033[33m\nProton X70 is not available. Sorry and come again next time. Thank you\033[0m";
	    		return;
			}
		}
		else
		{
			cout<<"\033[31m\nYour choice is invalid\033[0m";
			return;
		}
			do
			{
				cout<<"\nEnter Rental Days         : ";
				cin>>rentdays;
				//check user enter a number or not
				if(cin.fail())
				{
					cin.clear();
					cin.ignore(1000, '\n');
					cout<<"\033[31m\nInvalid choice. Please enter a number!\033[0m"<<endl;
				}
				if(rentdays<=0)
				{
					cout<<"\033[33m\nRental days must greater than 0!\033[0m"<<endl;
				}
			}while(rentdays<=0);
		rented=true;
	}
}

//save customer rental information to file
void CarRental::saveRental()
{
	//check whether customer has rented a car
	if(!rented)
	{
		cout<<"\033[31m\nYou are not rented any car yet. Please rent a car first. Thank you\033[0m"<<endl;
		return;
	}
	else
	{
		//save all record to file
		ofstream outRental("customerRent.txt", ios::app);
		//save the new receipt to file
		ofstream Receipt("Receipt.txt");
		if(outRental.fail())
		{
			cout<<"\033[31m\nCannot Open Rental File\033[0m";
			return;
		}
		else
		{
		outRental<<"\n========================================";
		outRental<<"\nName            : "<<name;
		outRental<<"\nAge             : "<<age;
		outRental<<"\nGender          : "<<gender;
		outRental<<"\nIC/Passport     : "<<inform;
		outRental<<"\nPhone Number    : "<<phone;
		outRental<<"\nEmail           : "<<email;
		outRental<<"\nDriving License : "<<license;
		outRental<<"\nCar             : "<<carName;
		outRental<<"\nRental Days     : "<<rentdays;
		outRental<<"\nPrice           : RM "<<fixed<<setprecision(2)<<price;
		outRental<<"\nDeposit 50%     : RM "<<fixed<<setprecision(2)<<deposit<<endl;
		outRental<<"\n========================================";
		
		Receipt<<"\n========================================";
		Receipt<<"\nName            : "<<name;
		Receipt<<"\nAge             : "<<age;
		Receipt<<"\nGender          : "<<gender;
		Receipt<<"\nIC/Passport     : "<<inform;
		Receipt<<"\nPhone Number    : "<<phone;
		Receipt<<"\nEmail           : "<<email;
		Receipt<<"\nDriving License : "<<license;
		Receipt<<"\nCar             : "<<carName;
		Receipt<<"\nRental Days     : "<<rentdays;
		Receipt<<"\nPrice           : RM "<<fixed<<setprecision(2)<<price;
		Receipt<<"\nDeposit 50%     : RM "<<fixed<<setprecision(2)<<deposit<<endl;
		Receipt<<"\n========================================";
		
		outRental.close();
		Receipt.close();
		cout<<"\033[32m\nRental File saved successfully!\033[0m"<<endl;
		}
	}
}

//calculate price based on selected car and rent days
void CarRental::calculatePrice()
{
	switch(car)
	{
		case 1:
			priceperday=100;
			break;
		case 2:
			priceperday=120;
			break;
		case 3:
			priceperday=200;
			break;
		case 4:
			priceperday=250;
			break;
	}
	price=priceperday*rentdays;
	deposit=price*0.5;
	cout<<"\nPrice: RM "<<fixed<<setprecision(2)<<price;
	cout<<"\nDeposit 50%: RM "<<fixed<<setprecision(2)<<deposit<<endl;
}

//return rented car and calculate late price if any
void CarRental::returnCar()
{
	//check whether customer has rented a car
	if(!rented)
	{
		cout<<"\033[31m\nYou are not rented any car yet. Please rent a car first. Thank you\033[0m"<<endl;
		return;
	}
	else
	{
		ofstream outRental("customerRent.txt", ios::app);
		ofstream Receipt("Receipt.txt");
        cout<<"\nName: "<<name;
		cout<<"\nAge: "<<age;
		cout<<"\nGender: "<<gender;
		cout<<"\nIC/Passport: "<<inform;
		cout<<"\nPhone Number: "<<phone;
		cout<<"\nEmail: "<<email;
		cout<<"\nDriving License: "<<license;
		cout<<"\nCar: "<<carName<<endl;
		do
			{
				cout<<"\nEnter Total Rental days: ";
				cin>>totalrentdays;
				//check user enter a number or not
				if(cin.fail())
				{
					cin.clear();
					cin.ignore(1000, '\n');
					cout<<"\033[31m\nInvalid choice. Please enter a number!\033[0m"<<endl;
				}
				if(totalrentdays<=0)
				{
					cout<<"\033[33m\nReturn days must greater than 0!\033[0m"<<endl;
				}
		}while(totalrentdays<=0);
		
		//return on time
		if(totalrentdays==rentdays)
		{
	    	latedays=0;
	    	lateprice=0;
	    	totalprice=price;
		}
		//no late return
		else if(totalrentdays<rentdays)
		{
			latedays=0;
			lateprice=0;
			totalprice=priceperday*totalrentdays;
		}
		//late return calculate
		else
		{
	    	latedays=totalrentdays-rentdays;
	    	lateprice=latedays*50;
	    	totalprice=price+lateprice;
	    	cout<<"\033[33m\nLate to return car must pay RM50 per day!!!\033[0m";
		}
		cout<<"\nLate Days: "<<latedays;
		cout<<"\nLate Price: "<<lateprice;
		cout<<"\nTotal Price: RM"<<fixed<<setprecision(2)<<totalprice<<endl;
		outRental<<"\nLate Days       : "<<latedays;
		outRental<<"\nLate Price      : "<<lateprice;
		outRental<<"\nTotal Price     : RM"<<fixed<<setprecision(2)<<totalprice<<endl;
		outRental<<"\n========================================";
		
		Receipt<<"\n========================================";
		Receipt<<"\nName            : "<<name;
		Receipt<<"\nAge             : "<<age;
		Receipt<<"\nGender          : "<<gender;
		Receipt<<"\nIC/Passport     : "<<inform;
		Receipt<<"\nPhone Number    : "<<phone;
		Receipt<<"\nEmail           : "<<email;
		Receipt<<"\nDriving License : "<<license;
		Receipt<<"\nCar             : "<<carName;
		Receipt<<"\nRental Days     : "<<rentdays;
		Receipt<<"\nPrice           : RM "<<fixed<<setprecision(2)<<price;
		Receipt<<"\nDeposit 50%     : RM "<<fixed<<setprecision(2)<<deposit<<endl;
		Receipt<<"\n========================================";
		Receipt<<"\nLate Days       : "<<latedays;
		Receipt<<"\nLate Price      : "<<lateprice;
		Receipt<<"\nTotal Price     : RM"<<fixed<<setprecision(2)<<totalprice<<endl;
		Receipt<<"\n========================================";
		
		outRental.close();
		Receipt.close();
	}
	if(car==1)
	{
		//update available quantity after customer succesfull return
		sagaQty++;
	}
	else if(car==2)
	{
		personaQty++;
	}
	else if(car==3)
	{
		x50Qty++;
	}
	else if(car==4)
	{
		x70Qty++;
	}
	//customer already return car
	rented=false; 
	returned=true;
}

//view customer rental status
void CarRental::viewRental()
{
	if(rented)
	{
		cout<<"\n----------------------------------------";
		cout<<"\n                Rented                  ";
		cout<<"\n----------------------------------------"<<endl;
		cout<<"\nName            : "<<name;
		cout<<"\nAge             : "<<age;
		cout<<"\nGender          : "<<gender;
		cout<<"\nIC/Passport     : "<<inform;
		cout<<"\nPhone Number    : "<<phone;
		cout<<"\nEmail           : "<<email;
		cout<<"\nDriving License : "<<license;
		cout<<"\nCar             : "<<carName;
		cout<<"\nRental Days     : "<<rentdays;
		cout<<"\nPrice           : RM "<<fixed<<setprecision(2)<<price;
		cout<<"\nDeposit 50%     : RM "<<fixed<<setprecision(2)<<deposit<<endl;
		cout<<"\n----------------------------------------"<<endl;
	}
	else if(returned)
	{
		cout<<"\n----------------------------------------";
		cout<<"\n               Returned                 ";
		cout<<"\n----------------------------------------"<<endl;
		cout<<"\nName            : "<<name;
		cout<<"\nAge             : "<<age;
		cout<<"\nGender          : "<<gender;
		cout<<"\nIC/Passport     : "<<inform;
		cout<<"\nPhone Number    : "<<phone;
		cout<<"\nEmail           : "<<email;
		cout<<"\nDriving License : "<<license;
		cout<<"\nCar             : "<<carName;
		cout<<"\nRental Days     : "<<rentdays;
		cout<<"\nPrice           : RM "<<fixed<<setprecision(2)<<price;
		cout<<"\nDeposit 50%     : RM "<<fixed<<setprecision(2)<<deposit;
		cout<<"\nLate Days       : "<<latedays;
		cout<<"\nLate Price      : "<<lateprice;
		cout<<"\nTotal Price     : RM"<<fixed<<setprecision(2)<<totalprice<<endl;
		cout<<"\n----------------------------------------"<<endl;
	}
	else
	{
		cout<<"\n------------------------------";
		cout<<"\n            Error             ";
		cout<<"\n------------------------------"<<endl;
		cout<<"\033[31m\nYou are not rented any car yet. Please rent a car first. Thank you\033[0m"<<endl;
	}
}

//display receipt from file
void CarRental::displayReceipt()
{
	ifstream inReceipt("Receipt.txt");
	string line;
	if(inReceipt.fail())
	{
		cout<<"\033[31m\nCannot Open Receipt File\033[0m";
		return;
	}
	cout<<"\n----------------------------------------";
	cout<<"\n               Receipt                  ";
	cout<<"\n----------------------------------------";
	//read file line by line
	while(getline(inReceipt, line))
	{
		cout<<line<<endl;
	}
	cout<<"\n----------------------------------------";
	inReceipt.close();
}

//logout function
void CarRental::logout()
{
	//reset data 
	rented=false;
	returned=false; 
	rentdays=0;
	totalrentdays=0;
	price=0;
	lateprice=0;
	deposit=0;
	totalprice=0;
	
	cout<<"\033[32m\nSuccessfully logged out!\033[0m"<<endl;
}

int main()
{
    int ans1, ans2;
    char confirmrent;
    CarRental customer;
    bool exitchoice=false;
	
while(true) 
{
	cout<<right; 
	cout<<setw(120)<<"================================================================================"<<endl;
	cout<<setw(120)<<"                               PROTON CAR RENTAL                                "<<endl;
	cout<<setw(120)<<"================================================================================"<<endl;
	cout<<setw(83)<<"1. Register"<<endl;
	cout<<setw(80)<<"2. Login"<<endl;
	if(exitchoice)
	{
		cout<<setw(79)<<"3. Exit"<<endl;
	}
		cout<<setw(85)<<"Enter your choice: ";
		cin>>ans1;
		//check user enter a number or not
		if(cin.fail())
		{
			cin.clear();
			cin.ignore(1000, '\n');
			cout<<setw(103)<<"\033[31mInvalid choice. Please enter a number!\033[0m"<<endl;
			continue;
		}
		
		if(ans1<1 || ans1>3)
		{
			cout<<setw(103)<<"\033[31mInvalid choice. Please try again!\033[0m"<<endl;
			continue;
		} 
	switch(ans1)
	{
		//user register
		case 1:
			cin.ignore(1000,'\n');
			customer.userregister();
			break;
		
		//user login
		case 2:
			cin.ignore(1000, '\n');
			customer.login();
			do
			{
				cout<<"\n========================================";
				cout<<"\n      Welcome to Proton Car Rental      ";
				cout<<"\n========================================";
				cout<<"\n1. All Type of Proton Cars";
				cout<<"\n2. Rent Car";
				cout<<"\n3. Return Car";
				cout<<"\n4. View Rental";
				cout<<"\n5. Display Receipt";
				cout<<"\n6. Logout";
				cout<<"\n7. Exit";
				cout<<"\nEnter your choice: ";
				cin>>ans2;
				//check user enter a number or not
				if(cin.fail())
				{
					cin.clear();
					cin.ignore(1000, '\n');
					cout<<setw(103)<<"\033[31mInvalid choice. Please enter a number!\033[0m"<<endl;
					continue;
				}
				if(ans2<1 || ans2>7)
				{
					cout<<"\033[31m\nInvalid choice. Please try again!\033[0m"<<endl;
					continue;
				}
				if(ans2==1)
				{
	    			customer.viewCars();
				}
				else if(ans2==2)
				{
	    			customer.rentCar();
	    			customer.calculatePrice();
	    			//ask user want to save rental or not
	    			cout<<"\nAre you want to save your rental? [Y/N]: ";
	    			cin>>confirmrent;
	    			switch(confirmrent)
	    			{
	    				case'Y':
	    					customer.saveRental();
	    					break;
	    				case'N':
	    					cout<<"\nRental not saved"<<endl;
	    					break;
					}
				}
				else if(ans2==3)
				{
				    customer.returnCar();
				}
				else if(ans2==4)
				{
				    customer.viewRental();
				}
				else if(ans2==5)
				{
				    customer.displayReceipt();
				}
				else if(ans2==6)
				{
					customer.logout();
					//if true to logout than back to menu include exit choice
					exitchoice=true;
					break; 
				}
				//exit program
				else if(ans2==7)
				{
					cout<<"\033[32m\nThank you for using Proton Cars Rental. Please come again!\033[0m"<<endl;
					exit(0);
				}
				else
				{
					cout<<"\033[31m\nInvalid choice. Please try again!\033[0m"<<endl;
				}
			}
			while(ans2!=6 && ans2!=7);
			break;
		
		//if user after logout want to exit immediately
		case 3:
			if(exitchoice)
			{
				cout<<setw(115)<<"\033[32mThank you for using Proton Cars Rental. Please come again!\033[0m"<<endl;
				exit(0);
			}
			else
			{
				cout<<setw(103)<<"\033[31mInvalid choice. Please try again!\033[0m"<<endl;
			}
			break;
		
			//invalid menu choice
			default:
				cout<<setw(103)<<"\033[31mInvalid choice. Please try again!\033[0m"<<endl; 
				break;
	}
}
return 0;
}
