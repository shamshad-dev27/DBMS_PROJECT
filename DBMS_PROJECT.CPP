#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<sstream>
using namespace std;


class Database{
   public:
   Database(){}
// Method for createTable.
   void createTable(const string& Name,const vector<string>& columnName, const vector<string>&columnType){
      Table NewTable;
        NewTable.tableName=Name;
         for(int i=0;i<columnName.size();i++){
            NewTable.columns.push_back({columnName[i],columnType[i]});
         }
         tables.push_back(NewTable);
   }
// Method for insertRecod.
void  insertRecorde( const string & TName,const vector<string>&Record){
   for(Table &table:tables){
    if(table.tableName==TName){
       if(Record.size()!=table.columns.size()){
        throw runtime_error("Invaild number of value for table "+ TName);
       }
       table.data.push_back(Record);
       return;
    }
   }
   throw runtime_error("Table Not found"+TName);
}
//Method for UpdateRecord.
void  updateRecorde(const string &TName,int rowIndex,int colIndex,const string &newValue){
    for(Table & table:tables)
    {
        if(table.tableName==TName){
            if(rowIndex>=0&&rowIndex<table.data.size()&& colIndex>=0&& colIndex<table.columns.size()){
                table.data[rowIndex][colIndex]=newValue;
                 return;
            }
           throw runtime_error("Invalid row or column index"+TName);
        }

    }
    throw runtime_error("Table Not found"+TName);
}
// Method for deleteRecord.
void deleteRecorde(const string &TName,int rowIndex){
    for(Table &table:tables){
        if(table.tableName==TName){
            if(rowIndex>=0&&rowIndex<table.data.size()){
                table.data.erase(table.data.begin()+rowIndex);
                return;
            }
            throw runtime_error("Invalid row or column index"+TName);
        }
    }
     throw runtime_error("Table Not found"+TName);
}
// Method for viewRecord.
void viewRecorde(const string & TName,int rowIndex){
    for(Table &table:tables){
       if(table.tableName==TName){
        cout<<table.tableName<<endl;
        cout<<"\t";
        for(Column &col:table.columns){
            cout<<col.name<<"\t";
        }
        cout<<endl;
        for(const vector<string> &row:table.data){
            for(const string &value:row){
             cout<<value<<"\t";
            }
            cout<<endl;
        }
        return; 
       }
    }
     throw runtime_error("Table Not found"+TName);
}
// Method for dumpTofile.
void dumpTofile(const string & fileName){
    ofstream file(fileName);
    if(!file.is_open()){
        throw runtime_error("Failed to open file for writing:"+fileName);
    }
    for(Table &table:tables){
        file<< "Table: "<<table.tableName<<endl;
        for(const Column & col:table.columns){
            file<< "\t"<<col.name<<"("<<col.type<<")"<<endl;
        }
         for(const vector<string> &row:table.data){
            for(const string &value:row){
             file<<value<<"\t";
            }
            file<<endl;
        }
         file<<endl;
    }
 file.close();
}

// Method for loadFromfile.
void loadFromfile(const string& fileName){
    ifstream file(fileName);
    if(!file.is_open()){
        throw runtime_error("Failed to open file for reading "+fileName);
    }
    while(!file.eof())
    {
        string line;
        getline(file,line);
        if(line.substr(0,7)=="Table: "){
            string tableName=line.substr(7);
            createTable(tableName,{},{});
             while (getline(file, line) && !line.empty()) {
                if (line.substr(0, 1) == "\t") {
                    stringstream ss(line.substr(1));
                    string columnName, columnType;
                    ss >> columnName >> columnType;
                   
                    tables.back().columns.push_back({columnName, columnType});
                } else {
                    stringstream ss(line);
                    vector<string> values;
                    string value;
                    while (ss >> value) {
                        values.push_back(value);
                    }
                    insertRecorde(tableName, values);
                }
            }
        }
    }
     file.close();
}

private:
//struct for column name and type
   struct Column{
     string name;
     string type;
   };
//struct for table
 struct Table{
    string tableName;
    vector<Column> columns;
    vector<vector<string>>data;
 };
//  vector for tablev3
vector<Table> tables;
};


int main(){
    Database db;
    string studentsdb="studentsdb";
    //Load db from file
    //db.loadFromFile(studentsdb);
    
    // Create a table
    db.createTable("students", {"id", "name", "age"}, {"int", "string", "int"});

    // Insert records
    db.insertRecorde("students", {"1", "Alice", "20"});
    db.insertRecorde("students", {"2", "Bob", "22"});    
    db.insertRecorde("students", {"2", "washim ", "22"});    
    db.insertRecorde("students", {"2", "sahi", "20"});    
    db.insertRecorde("students", {"2", "shamshad", "21"});    


    // Update a record
    db.updateRecorde("students", 0, 2, "22");

    // Delete a record
    // db.deleteRecorde("students", 1);

    // View records
    db.viewRecorde("students",0);

    //dump database into file
    db.dumpTofile(studentsdb);

    return 0;
}