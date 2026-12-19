#include<iostream>
#include<fstream>
#include<string>
using namespace std;
//structure to store the data of one student 
struct Student{
	int id;
	string name;
	int age;
	double marks;
};

Student students[100];//array to store all the students(maximum 100)
int total=0;//this shows how many students we have right now

/* function to check if id already exists 
it returns the position of student in array, if not found it returns -1 */
int findStudent(int id){
	for(int i=0;i<total;i++){
		if(students[i].id==id){
			return 1;
		}
	}
	return -1;
}
//function to take integer input with validation
//it keep asking untill user enters the numbers between min and max
int getNumber(string message,int min, int max){
	int number;
	cout<<message;
	cin>>number;


//if user enters the letters and numbers out of range, ask again
while(cin.fail()||number<min||number>max){
	cin.clear(); //clear the error
	cin.ignore(1000,'\n'); //remove the wrong input
	cout<<"Invalid input! Enter a number between"<<min<<"and"<<max<<":";
	cin>>number;}
	return number;
}


//function to take marks(0 to 100)
float getMarks(){
	float marks;
	cout<<"Enter the marks (0-100): ";
	cin>>marks;
	while(cin.fail()||marks<0||marks>100){
		cin.clear();
		cin.ignore(1000,'\n');
		cout<<"Invalid input! Enter marks between 0 and 100: ";
		cin>>marks;
		
	}
	return marks;
}

//function to save all the records in the file
void saveRecords(){
	ofstream file("students.txt");// open file for writing
	
	for(int i=0;i<total;i++){
		file<<students[i].id<<" "
			<<students[i].name<<" "
			<<students[i].age<<" "
			<<students[i].marks<<" "<<endl;
	}
	file.close();
}
//function to load records from file when program starts
void loadRecords(){
	ifstream file("students.txt");// open file for reading
	while(total<100&&file>>students[total].id
						 >>students[total].name
						 >>students[total].age
						 >>students[total].marks){
						 	total++;
						 }
						 file.close();
}

//Function to add a new student
void addStudent(){
	//check if array is full
	if(total==100){
		cout<<"Storage is full, cannot add more students!\n";
		return;
	}
	Student s;
	s.id=getNumber("Enter student ID: ",1,99999);
	// id should be unique
	if(findStudent(s.id)!=-1){
		cout<<"This ID already exists!"<<endl;
		return;
	}
	cout<<"Enter student name: ";
	cin.ignore(1000,'\n');
	getline(cin,s.name);
	
	s.age=getNumber("Enter age: ",1,100);
	s.marks=getMarks();
	
	students[total]=s;//put student in array
	total++;
	
	saveRecords(); // save in the file
	cout<<"Student added successfully!"<<endl;
	
}


//To show all students
void viewStudent(){
	if (total==0){
		cout<<"No records found."<<endl;
	}
	else{
		cout<<"\n------ All Students ------"<<endl;
		for(int i=0;i<total;i++){
		
		cout<<"ID: "<<students[i].id<<endl;
		cout<<"Name: "<<students[i].name<<endl;
		cout<<"Age: "<<students[i].age<<endl;
		cout<<"Marks: "<<students[i].marks<<endl;
		cout<<"--------------------------"<<endl;
	}
	}
}

//To search a student by id
void searchStudent(){
	int id=getNumber("Enter ID to search: ",1,99999);
	int position=findStudent(id);
	if(position==-1){
		cout<<"Student not found!"<<endl;
	}
	else{
		cout<<"\nStudent found: "<<endl;
		cout<<"ID: "<<students[position].id<<endl;
		cout<<"Name: "<<students[position].name<<endl;
		cout<<"Age: "<<students[position].age<<endl;
		cout<<"Marks: "<<students[position].marks<<endl;
	}
}
//Update a student
void updateStudent(){
	int id =getNumber("Enter ID of student to update: ",1,99999);
	int position=findStudent(id);
	if(position==-1){
		cout<<"Student not found!"<<endl;
	}
	else{
		cout<<"Enter new name(one word): ";
		cin>>students[position].name;
		students[position].age=getNumber("Enter new age: ",1,100);
		students[position].marks=getMarks();
		saveRecords();
		cout<<"Student updated successfully!"<<endl;
	}
}
//Delete a student
void deleteStudent(){
	int id=getNumber("Enter ID of student to delete: ",1,99999);
	int position=findStudent(id);
	if(position==-1){
		cout<<"Student not found!"<<endl;
	}
	else{
		for(int i=position;i<total-1;i++){
			students[i]=students[i+1];
		}
		total--;
		saveRecords();
		cout<<"Student deleted successfully!"<<endl;
	}
}
// To show the menu
void showMenu(){
	cout<<"\n===== STUDENT RECORD MANAGEMENT SYSTEM ====="<<endl;
	cout<<"1. Add Student"<<endl;
	cout<<"2. View Students"<<endl;
	cout<<"3. Search Student"<<endl;
	cout<<"4. Update Student"<<endl;
	cout<<"5. Delete Student"<<endl;
	cout<<"6. Save Records in File"<<endl;
	cout<<"7. Exit"<<endl;
	cout<<"============================================="<<endl;
}

int main(){
	int choice;
	loadRecords();
	cout<<"Records loaded: "<<total<<endl;
	do{
		showMenu();
		choice=getNumber("Enter your choice(1-7): ",1,7);
		
		switch(choice){
			case 1:
				addStudent();
				break;
				case 2:
					viewStudent();
					break;
					case 3:
						searchStudent();
						break;
						case 4:
							updateStudent();
							break;
							case 5:
								deleteStudent();
								break;
								case 6:
									saveRecords();
									cout<<"Records saved in file!"<<endl;
									break;
									case 7:
										saveRecords();
										cout<<"Program ended. Goodbye!"<<endl;
										break;
		}
	}while(choice !=7);
	return 0;
}
