#include<iostream>
#include<string>
#include<vector>
#include<fstream>


// Get row of grid as a string
void get_row(int r, const std::vector<std::string>& grid, std::string& out){
    int len = grid[0].size(); //num of columns (=length of row) is the lenght of each word
    for (int i=0; i<len; i++){
        out += (grid[r][i]);
    }
}

// Get column of grid as a stirng
void get_col(int c, const std::vector<std::string>& grid, std::string& out){
    int len = grid.size();      //num of rows (=length of a column) must be num of strings
    for (int i=0; i<len; i++){
        out += (grid[i][c]);
    }
}

// Get Substring 
void get_substr(const std::string& s, const int& len, const int& init_index, std::string& substr){
    // s is a row/column ; len is the length of required substring; init_index is the the index at which the substring starts
    for(int i=0; i< len; i++){
        substr += (s[init_index +i]);
    }
}

//Search function
void search_seq(const std::string& s,  const std::vector<std::string>& words, std::vector<int>& found_indices, std::vector<std::string>& found ){
    //found_index will return the indices of where the found words are on each row
    // s is a row/column
    // Words contain the words
    std::string substr;
    for (int i = 0; i<words.size(); i++){
        int n = words[i].size();
        if (n<=s.size()){   // so the substring being taken doesn't go beyond the lenght of the row/col
            for (int j=0; j<=(s.size() - n); j++){     //Subtract n becasue it is the rearranged condition that the starting index + length of subtring must be <= the lenght of s
                substr.clear();
                get_substr(s, n, j, substr);
                if (substr == words[i]){
                    found_indices.push_back(j);
                    found.push_back(words[i]);
                }
            }
        }
    }

}

//find item in vector function
int find(std::string s, const std::vector<std::string>& v){
    int index = -1;
    for (int i =0; i <v.size(); i++){
        if (v[i] == s){
            index = i;
        }
    }
    return index;
}

//Copy one vector into another 
void copy(const std::vector<std::string>& vin, std::vector<std::string>& vout){
    for (int i = 0; i<vin.size();i++){
        vout.push_back(vin[i]);
    }
}


//Find the words and format them
void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    //solution is the correclty formatted version with # 
    //not_found is the vector with all the words that are not in solution, but are in  vecotr words
    std::vector<std::string> found, all_found_words;
    std::string row, col;
    std::vector<int> found_indices;
    
    //initalise a hashtag grid
    int row_len = grid[0].size();
    int col_len = grid.size();

    for(int a=0; a<col_len; a++){
        std::string row;
        for (int b=0; b<row_len; b++){
            row.push_back('#');
        }
        solution.push_back(row);
    }
   
    //Check all rows
    for(int i=0; i<col_len;i++){
        get_row(i, grid, row);
        search_seq(row, words, found_indices, found);
        copy(found, all_found_words);

       

        //formatting horizontally
        for (int j=0; j<found.size();j++){
            for(int k=0; k<found[j].size();k++){
                solution[i][found_indices[j]+k] = found[j][k];    
                //found_indices in the line above gives the column where the word starts
            }
        }

        found.clear();
        found_indices.clear();
        row.clear();
    }

    //Check all columns
    for(int i=0; i<row_len;i++){
        get_col(i, grid, col);
        search_seq(col, words, found_indices, found);
        copy(found, all_found_words);

        //Formatting vertically 
        for (int j=0; j<found.size();j++){
            for(int k=0; k<found[j].size();k++){
                solution[found_indices[j]+k][i] = found[j][k];    
                

            }
   
        }


        col.clear();
        found.clear();
        found_indices.clear();
    }

    //not found vector
    for(int k=0; k<words.size();k++){
        int index = find(words[k], all_found_words);
        if(index==-1){
            not_found.push_back(words[k]);
        }

    }

}


// Main - testing the word_finder
   int main(){

    std::vector<std::string> grid = {
        "ahatecapij",
        "cmspekfcnk",
        "oskwpfmejc",
        "laksocksyo",
        "lpqokchwna",
        "ahwnixkaut",
        "raileuvbds",
        "nownadsjdj"
    };

    std::vector<std::string> words = {"socks","ask", "collar", "rail", "skirts", "hat", "cap", "coats", "bag"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;
 

    std::vector<std::string> expected_solution = {
        "#hat#cap##",
        "c#s#######",
        "o#k######c",
        "l##socks#o",
        "l########a",
        "a########t",
        "rail#####s",
        "##########",

   
    };

    std::vector<std::string> expected_not_found = {"skirts", "bag"};

    //Run the function to find the words in the grid
    find_words(grid, words, solution, not_found); 


    //testing each function individually for debuggin purposes

    //test get_row
    std::string row;
    get_row(0,grid,row);
    if(row == "ahatecapij"){
        std::cout<<"get_row works" <<std::endl;
    }
    else{
        std::cout<<"get_row doesn't work" <<std::endl;
    }
    
    //test get_col
    std::string col;
    get_col(0,grid,col);
    if(col == "acollarn"){
        std::cout<<"get_col works" <<std::endl;
    }
    else{
        std::cout<<"get_col doesn't work" <<std::endl;
    }

    //test get_substr
    std::string substr;
    get_substr("programming", 6,2, substr);    //string, length, starting index, output substring
    if(substr == "ogramm"){
        std::cout<<"get_substr works" <<std::endl;
    }
    else{
        std::cout<<"get_substr doesn't work" <<std::endl;
        std::cout<<substr<<std::endl;
    }
    
    //Outputs if the word_finder function works as expected
    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "word_finder function works" << std::endl;
    }
    else{
        std::cout << "word_finder function doesn't work" << std::endl;
    }

    //Ouput the solution
    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    //output the not found words
    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }


 

} 
