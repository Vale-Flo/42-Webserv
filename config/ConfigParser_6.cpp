#include "ConfigParser.hpp"

bool ConfigParser::containsOnlyValidChars(const std::string& str) {
	for (size_t i = 0; i < str.length(); ++i) {
		char c = str[i];
		// Only letters, numbers, hyphens and dots
		if (!std::isalnum(c) && c != '-' && c != '.') {
			return false;
		}
	}
	return true;
}

bool ConfigParser::isValidHostnameLabel(const std::string& label) {
	// Label cannot be empty
	if (label.empty()) {
		return false;
	}

	// Label cannot be longer than 63 characters (RFC)
	if (label.length() > 63) {
		return false;
	}

	// Cannot start or end with hyphen
	if (label[0] == '-' || label[label.length() - 1] == '-') {
		return false;
	}

	// Only alphanumeric characters and hyphens
	for (size_t i = 0; i < label.length(); ++i) {
		char c = label[i];
		if (!std::isalnum(c) && c != '-') {
			return false;
		}
	}

	return true;
}

bool ConfigParser::isValidHostname(const std::string& hostname) {
	// Empty hostname is invalid
	if (hostname.empty()) {
		std::cerr << "Error: Empty hostname" << std::endl;
		return false;
	}

	// Valid special cases
	if (hostname == "localhost") {
		return true;
	}

	// Check if it's an IP (basic validation)
	bool is_ip = true;
	size_t dot_count = 0;
	for (size_t i = 0; i < hostname.length(); ++i) {
		char c = hostname[i];
		if (c == '.') {
			dot_count++;
		} else if (!std::isdigit(c)) {
			is_ip = false;
			break;
		}
	}

	if (is_ip && dot_count == 3) {
		return true; // Assume valid IP (basic validation)
	}

	// Maximum total length (RFC 1123)
	if (hostname.length() > 253) {
		std::cerr << "Error: Hostname too long: " << hostname.length()
				  << " characters (max: 253)" << std::endl;
		return false;
	}

	// Cannot start or end with dot
	if (hostname[0] == '.' || hostname[hostname.length() - 1] == '.') {
		std::cerr << "Error: Hostname cannot start or end with dot: "
				  << hostname << std::endl;
		return false;
	}

	// Verify valid characters (no wildcards)
	if (!containsOnlyValidChars(hostname)) {
		std::cerr << "Error: Invalid characters in hostname: "
				  << hostname << std::endl;
		return false;
	}

	// Do not allow wildcards in webserv
	if (hostname.find('*') != std::string::npos) {
		std::cerr << "Error: Wildcards not supported in hostname: "
				  << hostname << std::endl;
		return false;
	}

	// Split into labels and validate each one
	std::vector<std::string> labels;
	std::string current_label;

	for (size_t i = 0; i < hostname.length(); ++i) {
		if (hostname[i] == '.') {
			if (!current_label.empty()) {
				labels.push_back(current_label);
				current_label.clear();
			}
		} else {
			current_label += hostname[i];
		}
	}

	// Add last label if it exists
	if (!current_label.empty()) {
		labels.push_back(current_label);
	}

	// Validate each label
	for (size_t i = 0; i < labels.size(); ++i) {
		if (!isValidHostnameLabel(labels[i])) {
			std::cerr << "Error: Invalid hostname label: '"
					  << labels[i] << "' in " << hostname << std::endl;
			return false;
		}
	}

	return true;
}
