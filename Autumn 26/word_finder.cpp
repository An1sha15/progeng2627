#include<iostream>
#include<string>
#include<vector>
#include<fstream>

//each row is an index of the vector 'grid' 
//each column in the csame index of each string in the vector 'grid'


// Get row of grid as a string
void get_row(int r, const std::vector<std::string>& grid, std::string& out){
    int len = grid[0].size();
    for (int i=0; i<len; i++){
        out += (grid[r][i]);
    }
}

// Get column of grid as a stirng
void get_col(int c, const std::vector<std::string>& grid, std::string& out){
    int len = grid.size();      //num of rows must be num of strings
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
void search_seq(const std::string& s,  const std::vector<std::string>& words, int& found_index, std::string& found ){
    //found_index will return the indices of where the found words are on each row
    // s is a row/column
    // Words contain the words
    std::string substr;
    for (int i = 0; i<words.size(); i++){
        int n = words[i].size();
        for (int j=0; j<s.size(); j++){
            substr.clear();
            get_substr(s, n, j, substr);
            if (substr == words[i]){
                found_index = j;
                found += (words[i]);
            }
        }


    }

}

//find in vector function
int find(std::string s, const std::vector<std::string>& v){
    int index = -1;
    for (int i =0; i <v.size(); i++){
        if (v[i] == s){
            index = i;
        }
    }
    return index;
}




void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    //solution is the correclty formatted version with # 
    //not_found is the vector with all the words that are not in solution, but are in  vecotr words
    std::vector<std::string> found, init_solution;
    std::string found_word, row, col;
    int found_index;
    
    //initalise a hashtag grid
    int row_len = grid[0].size();
    int col_len = grid.size();
    for(int a=0; a<row_len; a++){
        for (int b=0; a<col_len; b++){
            solution[a] += "#";
        }

    }
   
    //Check all rows
    for(int i=0; i<grid.size();i++){
        get_row(i, grid, row);
        search_seq(row, words, found_index, found_word);
        found.push_back(found_word);
    }

    //Check all columns
    for(int j=0; j<grid.size();j++){
        get_col(j, grid, col);
        search_seq(col, words, found_index, found_word);
        found.push_back(found_word);
    }

    for(int k=0; k<words.size();k++){
        int index = find(words[k], found);
        if(index==-1){
            not_found.push_back(words[k]);
        }

    }

//formatting the solution
// have the #### version and swap the appropriate ones out for the found words 
}

// 
// EXAMPLE MAIN - REWRITE LATER

   int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 
    for(int i=0; i<solution.size();i++){
        std::cout<<solution[i]<<std::endl;
    }

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

} 
