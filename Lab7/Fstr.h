#include <fstream>
#include <vector>
#include <string>

// fills exsisting vector and string with file content
void read_file(std::vector<char>& inp, std::string& encr, std::string path) {
	std::string buff; // Buffer of a line from a file
	std::ifstream file(path);
	if (file.is_open()) {
		while (getline(file, buff)) {
			for (char ch : buff) {
				inp.push_back(ch);
				encr += ch;
			}
		};
	}
	file.close();
}

// reads file to string
std::string read_file_str(std::string path) {
	std::string buff; // Buffer of a line from a file
	std::ifstream file(path);
	std::string str;
	if (file.is_open()) {
		while (getline(file, buff)) {
			for (char ch : buff) {
				str += ch;
			}
		};
	}
	file.close();
	return str;
}

// reads file to vector
std::vector<char> read_file_vec(std::string path) {
	std::string buff; // Buffer of a line from a file
	std::ifstream file(path);
	std::vector<char> vec;
	if (file.is_open()) {
		while (std::getline(file, buff)) {
			for (char ch : buff) {
				vec.push_back(ch);
			}
		};
	}
	file.close();
	return vec;
}

// fills file with string content
void write_file(std::string outp, std::string path) {
	std::ofstream file;
	file.open(path);
	if (file.is_open())
		file << outp;
	file.close();
}