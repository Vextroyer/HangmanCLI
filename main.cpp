#include<string>
#include<iostream>
#include<vector>
#include<set>
using namespace std;

void print_current_word(const string& word){
	for(auto c : word){
		cout<<c<<" ";
	}
}

int main(){
	string filename = "words.txt";
	vector<string> words;

	cout<<"Hello, welcome to hangman world!\n";
	cout<<"You have three oportunities to guess the word, have luck.\n";
	
	string target_word = "hello";
	string current_word(target_word.size(),'_');
	bool end_game = false;
	char user_input;
	set<char> used_characters;
	unsigned int lives = 3;
	size_t correct_letters = 0;
	while(!end_game){
		print_current_word(current_word);
		cout<<"LIVES: "<<lives;
		cout<<" > ";
		cin>>user_input;
		if(!isalpha(user_input)){
			cout<<"Please input a letter\n";
			continue;
		}
		user_input = tolower(user_input);

		if(used_characters.count(user_input) > 0){
			cout<<"You already used that letter.\n";
			continue;
		}

		bool letter_on_target = false;
		for(size_t i = 0;i < target_word.size();++i){
			if(target_word[i] == user_input){
				letter_on_target = true;
				current_word[i] = target_word[i];
				++correct_letters;
			}
		}
		used_characters.insert(user_input);
		if(!letter_on_target)--lives;
		if(lives == 0)end_game = true;
		if(correct_letters == target_word.size())end_game = true;
	}

	cout << "The word is " << target_word << '\n';
	if (lives == 0) cout<<"You lose\n";
	else cout<<"You win\n";

	return 0;
}