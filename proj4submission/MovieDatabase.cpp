#include "MovieDatabase.h"
#include "Movie.h"

#include <string>
#include <vector>
using namespace std;
//may not be a line after last movie record


MovieDatabase::MovieDatabase()
{
    
}
MovieDatabase::~MovieDatabase()
{
    for (int i=0;i<movies.size();i++){
        delete movies.at(i);
    }
    for (int i=0;i<toBeDeleted.size();i++){
        delete toBeDeleted.at(i);
    }
}

bool MovieDatabase::load(const string& filename)
{
    ifstream infile(filename);
    if (!infile){
       // std::cerr<<"ERROR: FI!"<<endl;
        return false;
    }
    
    std::string s;
    std::string id;
    std::string title;
    std::string year;
    std::vector <std::string>directors;
    std::vector<std::string> actors;
    std::vector<std::string> genres;
   // directorfake.push_back("placeholder");
    float rating=0;
    
    int index=0;
    int count=0;
    //User* temp;
    while (getline(infile,s)){
        if (s.empty()) {
           
          //  vector<std::string> directorss;
            //dynamically allocate vector to account for scope
            std::vector<string>* directorss= new vector<string>;
            std::vector<string>* actorss=new vector<string>;
            std::vector<string>* genress=new vector<string>;
            toBeDeleted.push_back(directorss);
            toBeDeleted.push_back(actorss);
            toBeDeleted.push_back(genress);

            
            //add movie with all its info
            for (int i=0;i<directors.size();i++){
                directorss->push_back(directors.at(i));
            }
            for (int i=0;i<actors.size();i++){
                actorss->push_back(actors.at(i));
            }
            for (int i=0;i<genres.size();i++){
                genress->push_back(genres.at(i));
            }
            Movie* temp=new Movie(id,title,year,*directorss,*actorss,*genress,rating);
            movies.push_back(temp);
           
            idMap.insert(id, index);
            for (int i=0;i<directors.size();i++){
                directorMap.insert(directors.at(i), index);
                //cout<<"INSERTED "<<directors.at(i)<<" Movie: "<<temp->get_title()<<endl;
                
            }
            for (int i=0;i<actors.size();i++){
                actorMap.insert(actors.at(i), index);
            }
            for (int i=0;i<genres.size();i++){
               genreMap.insert(genres.at(i), index);
            }
            index++;
         
            count=0;
            directors.clear();
            actors.clear();
            genres.clear();
            continue;
        }
        //account for line number
        switch (count){
            case 0:
                id=s;
                count++;
                break;
            case 1:
                title=s;
                count++;
                break;

            case 2:
                year=s;
                count++;
                break;

            case 3:
                stringToVector(s, &directors);
                count++;
                break;

            case 4:
                stringToVector(s, &actors);
                count++;
                break;

            case 5:
                stringToVector(s, &genres);
                count++;
                break;
            case 6:
               // cout<<s<<endl;
                rating=std::stof(s);
                count++;
                
        }
        
    }
            
    return true;  // Replace this line with correct code.

}



Movie* MovieDatabase::get_movie_from_id(const string& id) const
{
   // std::string newid=toLower(id);
    TreeMultimap<std::string,int>::Iterator i=idMap.find(id);
    if (!i.is_valid()) return nullptr;
    return movies.at(i.get_value());  // Replace this line with correct code.
}

vector<Movie*> MovieDatabase::get_movies_with_director(const string& director) const
{
    //std::string newdir=toLower(director);
    TreeMultimap<std::string,int>::Iterator i=directorMap.find(director);
    vector<Movie*> moviesWithDirector;
    //loop through iterators and add the movies w directorsc
    while (i.is_valid()){
        //cout<<"ADDING: "<<i.get_value()->get_title()<<endl;
        moviesWithDirector.push_back(movies.at(i.get_value()));
        i.advance();
    }// Replace this line with correct code.
   // cout<<"SIZE: "<<moviesWithDirector.size()<<endl;
    return moviesWithDirector;
}

vector<Movie*> MovieDatabase::get_movies_with_actor(const string& actor) const
{
    //std::string newactors=toLower(actor);
    TreeMultimap<std::string,int>::Iterator i=actorMap.find(actor);
    vector<Movie*> moviesWithActor;
    //loop through using iterator and add the movies with that actor
    while (i.is_valid()){
        moviesWithActor.push_back(movies.at(i.get_value()));
        i.advance();
    }
    return moviesWithActor;
}

vector<Movie*> MovieDatabase::get_movies_with_genre(const string& genre) const
{
    //std::string newgenres=toLower(genre);
    TreeMultimap<std::string,int>::Iterator i=genreMap.find(genre);
    vector<Movie*> moviesWithGenre;
    //loop through using iterator and add the movies with that genre
    while (i.is_valid()){
        moviesWithGenre.push_back(movies.at(i.get_value()));
        i.advance();
    }
    return moviesWithGenre;
}

void MovieDatabase::stringToVector(std::string s, std::vector<std::string>* vect){
    unsigned long i=0;
    while (i<s.size()){
        //find each word using commas
        unsigned long indexofComma=s.find(",",i);
        if (indexofComma<0 || indexofComma>s.size()) {
            vect->push_back(s.substr(i));
            break;
        }
       // cout<<indexofComma<<endl;
        string word=s.substr(i,indexofComma-i);
        vect->push_back(word);
        i=indexofComma+1;
    }
    
}


