// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file parser.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Definition of an argument parser class
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

// #define MAX_STR_LEN 4096

#include <iostream>
#include <itpp/base/array.h>
#include <itpp/base/mat.h>
#include <itpp/base/vec.h>
#include <itpp/itexports.h>

namespace ba7lya::dsp {

///
/// \addtogroup parser
///
/// \brief Argument Parser
/// \author Thomas Eriksson and Pal Frenger (Thanks to Svante Signell for
///         valuable input), modifications by Johan Bergman
///
/// This class parses strings to variables. The syntax is compatible with Matlab
/// and Octave. It can be used in several different ways. The following test
/// program and test data file gives several examples:
///
/// <ul>
/// <li> Use the Parser class on a parameter file </li>
/// <li> Use the Parser class on the command line input </li>
/// <li> Use the Parser class on a char pointer (usually the command line input) </li>
/// <li> Use the Parser class on a parameter file and a char pointer </li>
/// <li> Use the Parser class on an Array of strings </li>
/// <li> Use the Parser::get() method on a parameter file </li>
/// <li> Use the Parser::exist() method to check if variables exist </li>
/// </ul>
///
/// The test program looks as follows:
/// \include parser_test.cpp
///
/// The data file \c parser_test_data.txt looks as follows:
/// \include parser_test_data.txt
///
/// Beside the type-specific get methods, like get_int(), there is a templated
/// get method called get(), that can handle all variable types that have an
/// istream operator defined, e.g. Arrays. The get() method takes the variable
/// value as an input/output parameter. If the variable name cannot be found,
/// the old value is kept. Here is an example:
///
/// \code
/// // Declare and initialize a variable
/// Array<ivec> var;
/// set_array(var, "{[1] [2 3] [4 5 6]}");
///
/// // Let the Parser p get the variable named my_var_name
/// bool my_var_name_was_found = p.get(var, "my_var_name");
/// \endcode
///
/// In the above example, if \c my_var_name was not found, \c var keeps its old
/// value {[1] [2 3] [4 5 6]}. In non-silent mode, the get() method echoes the
/// variable values to the standard output in Matlab/Octave m-file style.
///

///
/// \ingroup parser
/// \brief Argument Parser Class
/// \author Thomas Eriksson and Pal Frenger (Thanks to Svante Signell for valuable input)
///
/// This class parses strings to variables. The syntax is compatible with Matlab
/// and Octave. It can be used in several different ways. See the Detailed Description
/// in the \ref parser module.
///

class parser2 {
public:
    parser2();

    /// @brief Sets input file name.
    /// @param filename
    parser2(const std::string& filename);

    /// @brief Uses argc and argv (command line arguments)
    /// @param argc
    /// @param argv
    parser2(int argc, char* argv[]);

    /// @brief Sets input file name and uses argc and argv (command line arguments)
    /// @param filename
    /// @param argc
    /// @param argv
    parser2(const std::string& filename, int argc, char* argv[]);

    /// @brief Sets and Array of strings
    /// @param setup
    parser2(const array<std::string>& setup);

    /// @brief Initialization function. Sets input file name.
    /// @param filename
    void init(const std::string& filename);

    /// @brief Initialization function. Uses argc and argv (command line arguments)
    /// @param argc
    /// @param argv
    void init(int argc, char* argv[]);

    /// @brief Initialization function. Sets input file name and uses argc and argv (command line
    /// arguments)
    /// @param filename
    /// @param argc
    /// @param argv
    void init(const std::string& filename, int argc, char* argv[]);

    /// @brief Initialization function. Sets and Array of strings
    /// @param setup
    void init(const array<std::string>& setup);

    /// @brief Sets silent mode if true, or verbose mode if false
    /// @param v
    void set_silentmode(bool v = true);

    /// @brief Check is \a name exists in the file.
    /// @param name
    /// @return Returns \c true if the \a name is found and \c false otherwise.
    bool exist(const std::string& name);

    /// @brief Get variable value if \a name can be found (and return true), otherwise keep old
    /// value (and return false)
    /// @tparam T
    /// @param var
    /// @param name
    /// @param num
    /// @return
    template<class T>
    bool get(T& var, const std::string& name, int num = -1);

    // Interpret variable \a name as a T object
    bool get_bool(const std::string& name, int num = -1);
    int get_int(const std::string& name, int num = -1);
    double get_double(const std::string& name, int num = -1);
    std::string get_string(const std::string& name, int num = -1);
    vec get_vec(const std::string& name, int num = -1);
    ivec get_ivec(const std::string& name, int num = -1);
    svec get_svec(const std::string& name, int num = -1);
    bvec get_bvec(const std::string& name, int num = -1);
    mat get_mat(const std::string& name, int num = -1);
    imat get_imat(const std::string& name, int num = -1);
    smat get_smat(const std::string& name, int num = -1);
    bmat get_bmat(const std::string& name, int num = -1);

private:
    // Find the string \c name
    std::string findname(
        const std::string& name,
        bool& error_flag,
        bool& print_flag,
        int num = 0,
        bool keep_brackets = false
    );

    void pre_parsing(void);

    array<std::string> SetupStrings;

    bool VERBOSE;
};

template<class T>
bool parser2::get(T& var, const std::string& name, int num) {
    bool error_flag, print_flag;
    std::string str = findname(name, error_flag, print_flag, num, true);
    std::istringstream buffer(str);
    if (error_flag) {
        if (VERBOSE) { std::cout << name << " = " << var << ";" << std::endl; }
    }
    else {
        buffer >> var;
        if (print_flag) { std::cout << name << " = " << var << std::endl; }
        else if (VERBOSE) { std::cout << name << " = " << var << ";" << std::endl; }
    }
    return !error_flag;
}

template<>
bool parser2::get(std::string& var, const std::string& name, int num);

template<>
bool parser2::get(int& var, const std::string& name, int num);

template<>
bool parser2::get(bool& var, const std::string& name, int num);

} // namespace ba7lya::dsp
