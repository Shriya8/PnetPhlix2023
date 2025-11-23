#include "Recommender.h"
#include "UserDatabase.h"
#include "MovieDatabase.h"
#include "Movie.h"
#include <map>
#include <unordered_map>
#include <cmath>

#include <string>
#include <vector>
#include <algorithm>

using namespace std;

const string USER_DATAFILE  = "/Users/shriyachar/Desktop/CS32/PnetPhlix-proj4/PnetPhlix-proj4/users.txt";
const string MOVIE_DATAFILE = "/Users/shriyachar/Desktop/CS32/PnetPhlix-proj4/PnetPhlix-proj4/movies.txt";

Recommender::Recommender(const UserDatabase& user_database,
                         const MovieDatabase& movie_database): userDatabase(user_database),movieDatabase(movie_database)
{
    // Replace this line with correct code.
}

vector<MovieAndRank> Recommender::recommend_movies(const string& user_email, int movie_count) const
{
   // cout<<"entered fn"<<endl;
    User* u=userDatabase.get_user_from_email(user_email);
    if (u==nullptr) return vector<MovieAndRank>();
    //make sure user exists
   // cout<<u->get_full_name()<<endl;
    unordered_map<Movie*,int> movieScores;
    //int score=0;
    vector<std::string> pastMovies=u->get_watch_history();
    //for (int i=0;i<pastMovies.size();i++){
     //   cout<<"PAST MOVIE"<<pastMovies.at(i)<<endl;
   // }
   
    
    for (std::string movie:pastMovies){
        //cout<<movie<<endl;
        Movie* thisOne= movieDatabase.get_movie_from_id(movie);
       // cout<<thisOne->get_title()<<endl;
        if (thisOne==nullptr) break; //make sure the movie exists
        
       // cout<<thisOne->get_directors().size()<<endl;
        for (std::string director: thisOne->get_directors()){
            for (Movie* m: movieDatabase.get_movies_with_director(director)){//loop through all the matching diretor movies
                movieScores[m]+=20;
            }
        }
       // cout<<thisOne->get_actors().size()<<endl;
        for (std::string actor: thisOne->get_actors()){//loop through all matching actor movies
            for (Movie* m: movieDatabase.get_movies_with_actor(actor)){
                movieScores[m]+=30;
            }
        }
       // cout<<thisOne->get_genres().size()<<endl;
        for (std::string genre: thisOne->get_genres()){//loop through all matching genre movies
            for (Movie* m: movieDatabase.get_movies_with_genre(genre)){
                movieScores[m]++;
            }
        }
    }
    unordered_map <Movie*,int>::iterator iter; //for efficiency
    
    vector<keyData> sortedMovies;
    for (iter=movieScores.begin();iter!=movieScores.end();iter++){
        if (iter->second>=1){
            for (int i=0;i<pastMovies.size();i++){
                if (pastMovies.at(i)==iter->first->get_id()){
                   // cout<<"ERASED: "<<iter->first->get_id();
                    iter=movieScores.erase(iter);//remove already watched movies
                    i--;
                }
            }
            //use our own struct to sort stuff later
            keyData thisOne(iter->second,iter->first->get_rating(),iter->first->get_title(),iter->first->get_id());
            sortedMovies.push_back(thisOne);
        }
    }
    std::sort(sortedMovies.begin(), sortedMovies.end(), compare);
    vector<MovieAndRank> finalRanking;
    
    int looptimes=0;
    //account for the number of movies requested not existing
    if (sortedMovies.size()<movie_count){
        looptimes=sortedMovies.size();
    }else{
        looptimes=movie_count;
    }
    for (int i=0;i<looptimes;i++){
        MovieAndRank toAdd(sortedMovies.at(i).idnum,sortedMovies.at(i).score);//finally create all the movies in the form of the desired struct
        finalRanking.push_back(toAdd);
    }
    return finalRanking;
}

