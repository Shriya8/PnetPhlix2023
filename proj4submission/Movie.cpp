#include "Movie.h"

#include <string>
#include <vector>
using namespace std;

Movie::Movie(const string& id, const string& title, const string& release_year,
             const vector<string>& d, const vector<string>& a,
             const vector<string>& g, float rating): idnum(id),title(title),year(release_year),rating(rating), directors(d),actors(a),genres(g)
{
   /* idnum=id;
    year=release_year;
    this->title=title;
    for (int i=0;i<directors.size();i++){
        directors.push_back(d.at(i));
    }
    for (int i=0;i<actors.size();i++){
        actors.push_back(a.at(i));
    }
    for (int i=0;i<genres.size();i++){
        genres.push_back(g.at(i));
    }*/
    
    
}



string Movie::get_id() const
{
    return idnum;  // Replace this line with correct code.
}

string Movie::get_title() const
{
    return title;  // Replace this line with correct code.
}

string Movie::get_release_year() const
{
    return year;  // Replace this line with correct code.
}

float Movie::get_rating() const
{
    return rating;  // Replace this line with correct code.
}

vector<string> Movie::get_directors() const
{
    return directors;  // Replace this line with correct code.
}

vector<string> Movie::get_actors() const
{
    return actors;  // Replace this line with correct code.
}

vector<string> Movie::get_genres() const
{
    return genres;  // Replace this line with correct code.
}
