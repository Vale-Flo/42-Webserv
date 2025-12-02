#include "ServerConfig2.hpp"

// ServerConfig constructor with default values
ServerConfig::ServerConfig()
	: port(8080),
	  host("localhost"),
	  server_name(""),
	  root("./www"),
	  index("index.html"),
	  client_max_body_size(1000000),
	  default_error_page("")
{
	// locations vector auto-initializes empty
	// error_pages map auto-initializes empty
}

ServerConfig::~ServerConfig() {
	std::cout << "ServerConfig destructor: freeing " << locations.size() << " locations" << std::endl;
	for (size_t i = 0; i < locations.size(); ++i) {
		std::cout << "Deleting location " << i << ": " << locations[i]->path << std::endl;
		delete locations[i];
	}
	locations.clear();
	std::cout << "ServerConfig destructor: done" << std::endl;
}


// Critical method for Part C - finds the best matching location for a given path
const LocationConfig *ServerConfig::findLocation(const std::string &path) const
{
	const LocationConfig *bestMatch = NULL;
	size_t longestMatch = 0;

	// Find the most specific location that matches the path
	 for (std::vector<LocationConfig*>::const_iterator it = locations.begin(); it != locations.end(); ++it)
	{
		const LocationConfig* loc = *it;  // dereference pointer
		if (path.find(loc->path) == 0 && loc->path.length() > longestMatch)
		{
			bestMatch = loc;
			longestMatch = loc->path.length();
		}
	}

	return bestMatch;
}

// LocationConfig constructor with default values
LocationConfig::LocationConfig()
	: path(""),
	  root(""),
	  index(""),
	  autoindex(false),
	  upload_dir(""),
	  cgi_extension(""),
	  cgi_path(""),
	  client_max_body_size(0),
	  has_return(false),
	  return_code(0),
	  return_url("")

{
	// methods vector auto-initializes empty
}
