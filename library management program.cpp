#include<iostream>

using namespace std;

class library {

	private:

		string b[5]= {"Available","Available","Available","Available","Available"}, d[5]= {"----------","----------","----------","----------","----------",}, r, h;
		int n;

	public:

		void table() {

			cout<<"\t\t\tLIBRARY MANGEMENT SYSTEM"<<endl;
			cout<<"\t___________________________________________"<<endl<<endl;
			cout<<"\tAvailable Books\t "<<"   status"<<endl<<endl;
			cout<<"\t1.OOP           |  "<<b[0]<<" | "<<d[0]<<endl;
			cout<<"\t2.DLD           |  "<<b[1]<<" | "<<d[1]<<endl;
			cout<<"\t3.STATISTICS    |  "<<b[2]<<" | "<<d[2]<<endl;
			cout<<"\t4.NETWORKING    |  "<<b[3]<<" | "<<d[3]<<endl;
			cout<<"\t5.PHYCOLOGY     |  "<<b[4]<<" | "<<d[4]<<endl;
			cout<<"\t___________________________________________"<<endl<<endl;

		}
		void issue() {
			table();
			cout<<"Enter your name:"<<endl;
			cin>>r;
			cout<<"\nEnter  Number of book:"<<endl;
			cin>>n;
			cout<<"\nEnter Date:"<<endl;
			cin>>h;

			switch(n) {

				case 1: {

					b[0]=" issued. ";
					d[0]=h;
					system("cls");
					table();
					break;
				}
				case 2: {

					b[1]=" issued.";
					d[1]=h;
					system("cls");
					table();
					break;
				}
				case 3: {

					b[2]=" issued.";
					d[2]=h;
					system("cls");
					table();
					break;
				}
				case 4: {

					b[3]=" issued.";
					d[3]=h;
					system("cls");
					table();
					break;
				}
				case 5: {

					b[4]=" issued.";
					d[4]=h;
					system("cls");
					table();
					break;
				}

				default:
					cout<<"Invalid entry";

			}


		}


		void Return() {
			table();
			cout<<"Enter Number of book"<<endl;
			cin>>n;

			switch(n) {

				case 1: {

					b[0]="Available";
					d[0]="----------";
					system("cls");
					table();
					break;
				}
				case 2: {

					b[1]="Available";
					d[1]="----------";
					system("cls");
					table();
					break;
				}
				case 3: {

					b[2]="Available";
					d[2]="----------";
					system("cls");
					table();
					break;
				}
				case 4: {

					b[3]="Available";
					d[3]="----------";
					system("cls");
					table();
					break;
				}
				case 5: {

					b[4]="Available";
					d[4]="----------";
					system("cls");
					table();
					break;
				}

				default:
					cout<<"Invalid entry";

			}

		}

};

int main() {

	string j;
	cout<<"\nDo you want to open Library Management System (yes/no) ?\n";
	cin>>j;
	system("cls");
	if(j=="yes") {

		int k;
		library obj;
		while(9) {
			cout<<"What Do You Want?"<<endl;
			cout<<"1.Issue any book on your name";
			cout<<"\n2.Return any book"<<endl;
			cout<<"3.Exit"<<endl;
			cin>>k;
			system("cls");
			if(k==1) {
				obj.issue();
			} else if(k==2) {
				obj.Return();
			} else if(k==3) {
				return 0;
			} else
				cout<<"Invalid Entry";
		}

	}
	return 0;
}

