//
//
//
//
//

#include <fstream>

#include <Options.h>
#include <Application.h>

// Remove the blanks (and the CR of Windows line endings) around a string
static std::string trim(const std::string& s)
{
   const char* blanks = " \t\r";
   std::string::size_type first = s.find_first_not_of(blanks);

   if (first == std::string::npos)
   {
      return "";
   }
   return s.substr(first,s.find_last_not_of(blanks)-first+1);
}

Options::Options(std::string fileName)
{
   optionFileName = fileName;
   load(fileName);
}

Options::~Options()
{
   save(optionFileName);
}

int Options::getIntOption(std::string optionName)
{
   return(atoi(options[optionName].data()));
}

std::string Options::getStringOption(std::string optionName)
{
   debug("Option name = %s\n",optionName.c_str());
   return(options[optionName]);
}

void Options::save(const std::string fileName) const
{
}

void Options::load(const std::string fileName)
{
   std::ifstream options_file;
   std::string optionName;
   std::string optionValue;
   std::string buffer;
   unsigned int line_number;
   std::string::size_type equal_position;
   
   options_file.open(fileName.data(),std::fstream::in);
   if (!options_file.is_open())
   {
      error("Cannot open option file %s\n",fileName.c_str());
   }
   else
   {
      info("Opened the option file %s successfully\n",fileName.c_str());
      line_number = 1;
   
      while(getline(options_file ,buffer))
      {
         info("Read %s\n",buffer.c_str());
         if ((buffer.find('#')==std::string::npos) && !trim(buffer).empty())
         {
            equal_position = buffer.find('=');
            if (equal_position!=std::string::npos)
            {
               optionName = trim(buffer.substr(0,equal_position));
               optionValue = trim(buffer.substr(equal_position+1));
               options[optionName] = optionValue;
               info("Read option %s,%s\n",optionName.c_str(),optionValue.c_str());
            }
            else
            {
               error("Option file skipped line %d missing =\n",line_number);
            }
         }
         line_number++;
      }
      options_file.close();
   }
}

void Options::print() const
{
   debug("printing Options at %x",this);
}

unsigned int Options::size() const
{
}
