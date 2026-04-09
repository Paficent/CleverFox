#include <memory>
#include <stdexcept>
#include <cstdint>
// ===================================================================
//
// Description		
//		Contains the implementation of SFSObject
//
// Revision history
//		Date			Description
//		30-Nov-2012		First version
//
// ===================================================================
#include "SFSObject.h"
#include "../../Protocol/Serialization/DefaultSFSDataSerializer.h"

namespace Sfs2X {
namespace Entities {
namespace Data {

// -------------------------------------------------------------------
// Constructor
// -------------------------------------------------------------------
SFSObject::SFSObject()
{
	dataHolder = std::shared_ptr<map<string, std::shared_ptr<SFSDataWrapper> > >(new map<string, std::shared_ptr<SFSDataWrapper> >());
	serializer = DefaultSFSDataSerializer::Instance();
}

// -------------------------------------------------------------------
// Destructor
// -------------------------------------------------------------------
SFSObject::~SFSObject()
{
	dataHolder->clear();
	dataHolder = std::shared_ptr<map<string, std::shared_ptr<SFSDataWrapper> > >();
}

// -------------------------------------------------------------------
// NewFromObject
// -------------------------------------------------------------------
std::shared_ptr<SFSObject> SFSObject::NewFromObject(std::shared_ptr<void> o)
{
	throw std::runtime_error("Not implemented"); 
}


// -------------------------------------------------------------------
// NewFromBinaryData
// -------------------------------------------------------------------
std::shared_ptr<SFSObject> SFSObject::NewFromBinaryData(std::shared_ptr<ByteArray> ba)
{
	return (std::static_pointer_cast<SFSObject>)(DefaultSFSDataSerializer::Instance()->Binary2Object(ba));
}

// -------------------------------------------------------------------
// NewInstance
// -------------------------------------------------------------------
std::shared_ptr<SFSObject> SFSObject::NewInstance()
{
	std::shared_ptr<SFSObject> returned (new SFSObject());
	return returned;
}

// -------------------------------------------------------------------
// Dump
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::Dump()
{
	std::shared_ptr<string> strDump (new string());
	strDump->append(1, DefaultObjectDumpFormatter::TOKEN_INDENT_OPEN);
	std::shared_ptr<SFSDataWrapper> wrapper;

	long int type;

	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	for(iterator = dataHolder->begin(); iterator != dataHolder->end(); ++iterator)
	{
		wrapper = iterator->second;
		string key = iterator->first;
		type = wrapper->Type();

		strDump->append("(");
		
		switch (type)
		{
		case SFSDATATYPE_NULL: strDump->append("null"); break;
		case SFSDATATYPE_BOOL: strDump->append("bool"); break;
		case SFSDATATYPE_BYTE: strDump->append("byte"); break;
		case SFSDATATYPE_SHORT: strDump->append("short"); break;
		case SFSDATATYPE_INT: strDump->append("int"); break;
		case SFSDATATYPE_LONG: strDump->append("long"); break;
		case SFSDATATYPE_FLOAT: strDump->append("float"); break;
		case SFSDATATYPE_DOUBLE: strDump->append("double"); break;
		case SFSDATATYPE_UTF_STRING: strDump->append("utf_string"); break;
		case SFSDATATYPE_BOOL_ARRAY: strDump->append("bool_array"); break;
		case SFSDATATYPE_BYTE_ARRAY: strDump->append("byte_array"); break;
		case SFSDATATYPE_SHORT_ARRAY: strDump->append("short_array"); break;
		case SFSDATATYPE_INT_ARRAY: strDump->append("int_array"); break;
		case SFSDATATYPE_LONG_ARRAY: strDump->append("long_array"); break;
		case SFSDATATYPE_FLOAT_ARRAY: strDump->append("float_array"); break;
		case SFSDATATYPE_DOUBLE_ARRAY: strDump->append("double_array"); break;
		case SFSDATATYPE_UTF_STRING_ARRAY: strDump->append("utf_string_array"); break;
		case SFSDATATYPE_SFS_ARRAY: strDump->append("sfs_array"); break;
		case SFSDATATYPE_SFS_OBJECT: strDump->append("sfs_object"); break;
		case SFSDATATYPE_CLASS: strDump->append("class"); break;
		}

		strDump->append(")");

		strDump->append(" ");
		strDump->append(key);
		strDump->append(": ");

		switch (type)
		{
		case SFSDATATYPE_NULL: break;
		case SFSDATATYPE_BOOL: 
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%d]"));
				StringFormatter<bool> (temporaryString, format, *((bool*)(wrapper->Data().get())));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_BYTE:
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%d]"));
				StringFormatter<unsigned char> (temporaryString, format, *((unsigned char*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_SHORT: 
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%d]"));
				StringFormatter<short int> (temporaryString, format, *((short int*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_INT: 
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%ld]"));
				StringFormatter<long int> (temporaryString, format, *((long int*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_LONG: 
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%ld]"));
				StringFormatter<long long> (temporaryString, format, *((long long*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_FLOAT: 
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%f]"));
				StringFormatter<float> (temporaryString, format, *((float*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_DOUBLE:
			{
				std::shared_ptr<string> temporaryString (new string());
		
				std::shared_ptr<string> format (new string("[%f]"));
				StringFormatter<double> (temporaryString, format, *((double*)wrapper->Data().get()));

				strDump->append(*temporaryString);

				break;
			}
		case SFSDATATYPE_UTF_STRING: 
			{
				strDump->append("[");
				strDump->append(*((string*)wrapper->Data().get()));
				strDump->append("]");

				break;
			}
		case SFSDATATYPE_BOOL_ARRAY: 
			{
				strDump->append("[");

				vector<bool>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<bool>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<bool>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%d]"));
					StringFormatter<bool> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_BYTE_ARRAY: 
			{
				strDump->append("[");

				vector<unsigned char>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<unsigned char>*)(((ByteArray*)wrapper->Data().get())->Bytes().get()))->begin(); iteratorWrapperData != ((vector<unsigned char>*)(((ByteArray*)wrapper->Data().get())->Bytes().get()))->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%d]"));
					StringFormatter<unsigned char> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_SHORT_ARRAY:
			{
				strDump->append("[");

				vector<short int>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<short int>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<short int>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%d]"));
					StringFormatter<short int> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}

		case SFSDATATYPE_INT_ARRAY:
			{
				strDump->append("[");

				vector<long int>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<long int>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<long int>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%ld]"));
					StringFormatter<long int> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}

		case SFSDATATYPE_LONG_ARRAY: 
			{
				strDump->append("[");

				vector<long long>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<long long>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<long long>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%lld]"));
					StringFormatter<long long> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_FLOAT_ARRAY: 
			{
				strDump->append("[");

				vector<float>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<float>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<float>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%f]"));
					StringFormatter<float> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_DOUBLE_ARRAY:
			{
				strDump->append("[");

				vector<double>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<double>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<double>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%f]"));
					StringFormatter<double> (temporaryString, format, *iteratorWrapperData);

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_UTF_STRING_ARRAY: 
			{
				strDump->append("[");

				vector<string>::iterator iteratorWrapperData;
				for(iteratorWrapperData = ((vector<string>*)wrapper->Data().get())->begin(); iteratorWrapperData != ((vector<string>*)wrapper->Data().get())->end(); ++iteratorWrapperData)
				{
					std::shared_ptr<string> temporaryString (new string());
		
					std::shared_ptr<string> format (new string("[%s]"));
					StringFormatter<const char*> (temporaryString, format, iteratorWrapperData->c_str());

					strDump->append(*temporaryString);
				}

				strDump->append("]");

				break;
			}
		case SFSDATATYPE_SFS_ARRAY: strDump->append(*(((SFSArray*)wrapper->Data().get())->GetDump(false))); break;
		case SFSDATATYPE_SFS_OBJECT: strDump->append(*(((SFSObject*)wrapper->Data().get())->GetDump(false))); break;
		case SFSDATATYPE_CLASS:  break;
		}

		strDump->append(1, DefaultObjectDumpFormatter::TOKEN_DIVIDER);
	}

	// We do this only if the object is not empty
	if (Size() > 0) 
	{
		strDump = std::shared_ptr<string>(new string(strDump->substr(0, strDump->size() - 1)));
	}

	strDump->append(1, DefaultObjectDumpFormatter::TOKEN_INDENT_CLOSE);

	return strDump;
}

// Type getters
// Raw

// -------------------------------------------------------------------
// GetData
// -------------------------------------------------------------------
std::shared_ptr<SFSDataWrapper> SFSObject::GetData(string key) 
{
	return dataHolder->at(key);
}

// -------------------------------------------------------------------
// GetData
// -------------------------------------------------------------------
std::shared_ptr<SFSDataWrapper> SFSObject::GetData(std::shared_ptr<string> key) 
{
	return GetData(*key);
}

// -------------------------------------------------------------------
// GetBool
// -------------------------------------------------------------------
std::shared_ptr<bool> SFSObject::GetBool(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<bool>(new bool());
	}

	return (std::static_pointer_cast<bool>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetBool
// -------------------------------------------------------------------
std::shared_ptr<bool> SFSObject::GetBool(std::shared_ptr<string> key) 
{
	return GetBool(*key);
}

// -------------------------------------------------------------------
// GetByte
// -------------------------------------------------------------------
std::shared_ptr<unsigned char> SFSObject::GetByte(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<unsigned char>(new unsigned char());
	}

	return (std::static_pointer_cast<unsigned char>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetByte
// -------------------------------------------------------------------
std::shared_ptr<unsigned char> SFSObject::GetByte(std::shared_ptr<string> key) 
{
	return GetByte(*key);
}

// -------------------------------------------------------------------
// GetShort
// -------------------------------------------------------------------
std::shared_ptr<short int> SFSObject::GetShort(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<short int>(new short int());
	}

	return (std::static_pointer_cast<short int>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetShort
// -------------------------------------------------------------------
std::shared_ptr<short int> SFSObject::GetShort(std::shared_ptr<string> key) 
{
	return GetShort(*key);
}

// -------------------------------------------------------------------
// GetInt
// -------------------------------------------------------------------
std::shared_ptr<long int> SFSObject::GetInt(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<long int>(new long int());
	}

	return (std::static_pointer_cast<long int>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetInt
// -------------------------------------------------------------------
std::shared_ptr<long int> SFSObject::GetInt(std::shared_ptr<string> key) 
{
	return GetInt(*key);
}

// -------------------------------------------------------------------
// GetLong
// -------------------------------------------------------------------
std::shared_ptr<long long> SFSObject::GetLong(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<long long>(new long long());
	}

	return (std::static_pointer_cast<long long>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetLong
// -------------------------------------------------------------------
std::shared_ptr<long long> SFSObject::GetLong(std::shared_ptr<string> key) 
{
	return GetLong(*key);
}

// -------------------------------------------------------------------
// GetFloat
// -------------------------------------------------------------------
std::shared_ptr<float> SFSObject::GetFloat(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<float>(new float());
	}

	return (std::static_pointer_cast<float>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetFloat
// -------------------------------------------------------------------
std::shared_ptr<float> SFSObject::GetFloat(std::shared_ptr<string> key) 
{
	return GetFloat(*key);
}

// -------------------------------------------------------------------
// GetDouble
// -------------------------------------------------------------------
std::shared_ptr<double> SFSObject::GetDouble(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<double>(new double());
	}

	return (std::static_pointer_cast<double>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetDouble
// -------------------------------------------------------------------
std::shared_ptr<double> SFSObject::GetDouble(std::shared_ptr<string> key) 
{
	return GetDouble(*key);
}

// -------------------------------------------------------------------
// GetUtfString
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetUtfString(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<string>();
	}

	return (std::static_pointer_cast<string>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetUtfString
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetUtfString(std::shared_ptr<string> key) 
{
	return GetUtfString(*key);
}

// -------------------------------------------------------------------
// GetText
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetText(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<string>();
	}

	return (std::static_pointer_cast<string>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetText
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetText(std::shared_ptr<string> key)
{
	return GetText(*key);
}

// -------------------------------------------------------------------
// GetArray
// -------------------------------------------------------------------
std::shared_ptr<vector<unsigned char> > SFSObject::GetArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<unsigned char> >();
	}

	return (std::static_pointer_cast<vector<unsigned char> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetArray
// -------------------------------------------------------------------
std::shared_ptr<vector<unsigned char> > SFSObject::GetArray(std::shared_ptr<string> key) 
{
	return GetArray(*key);
}

// Arrays

// -------------------------------------------------------------------
// GetBoolArray
// -------------------------------------------------------------------
std::shared_ptr<vector<bool> > SFSObject::GetBoolArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<bool> >();
	}

	return (std::static_pointer_cast<vector<bool> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetBoolArray
// -------------------------------------------------------------------
std::shared_ptr<vector<bool> > SFSObject::GetBoolArray(std::shared_ptr<string> key) 
{
	return GetBoolArray(*key);
}

// -------------------------------------------------------------------
// GetByteArray
// -------------------------------------------------------------------
std::shared_ptr<ByteArray> SFSObject::GetByteArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<ByteArray>();
	}

	return (std::static_pointer_cast<ByteArray>)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetByteArray
// -------------------------------------------------------------------
std::shared_ptr<ByteArray> SFSObject::GetByteArray(std::shared_ptr<string> key) 
{
	return GetByteArray(*key);
}

// -------------------------------------------------------------------
// GetShortArray
// -------------------------------------------------------------------
std::shared_ptr<vector<short int> > SFSObject::GetShortArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<short int> >();
	}

	return (std::static_pointer_cast<vector<short int> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetShortArray
// -------------------------------------------------------------------
std::shared_ptr<vector<short int> > SFSObject::GetShortArray(std::shared_ptr<string> key) 
{
	return GetShortArray(*key);
}

// -------------------------------------------------------------------
// GetIntArray
// -------------------------------------------------------------------
std::shared_ptr<vector<long int> > SFSObject::GetIntArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<long int> >();
	}
	
	return (std::static_pointer_cast<vector<long int> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetIntArray
// -------------------------------------------------------------------
std::shared_ptr<vector<long int> > SFSObject::GetIntArray(std::shared_ptr<string> key) 
{
	return GetIntArray(*key);
}

// -------------------------------------------------------------------
// GetLongArray
// -------------------------------------------------------------------
std::shared_ptr<vector<long long> > SFSObject::GetLongArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<long long> >();
	}

	return (std::static_pointer_cast<vector<long long> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetLongArray
// -------------------------------------------------------------------
std::shared_ptr<vector<long long> > SFSObject::GetLongArray(std::shared_ptr<string> key) 
{
	return GetLongArray(*key);
}

// -------------------------------------------------------------------
// GetFloatArray
// -------------------------------------------------------------------
std::shared_ptr<vector<float> > SFSObject::GetFloatArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<float> >();
	}

	return (std::static_pointer_cast<vector<float> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetFloatArray
// -------------------------------------------------------------------
std::shared_ptr<vector<float> > SFSObject::GetFloatArray(std::shared_ptr<string> key) 
{
	return GetFloatArray(*key);
}

// -------------------------------------------------------------------
// GetDoubleArray
// -------------------------------------------------------------------
std::shared_ptr<vector<double> > SFSObject::GetDoubleArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<double> >();
	}

	return (std::static_pointer_cast<vector<double> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetDoubleArray
// -------------------------------------------------------------------
std::shared_ptr<vector<double> > SFSObject::GetDoubleArray(std::shared_ptr<string> key) 
{
	return GetDoubleArray(*key);
}

// -------------------------------------------------------------------
// GetUtfStringArray
// -------------------------------------------------------------------
std::shared_ptr<vector<string> > SFSObject::GetUtfStringArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<vector<string> >();
	}

	return (std::static_pointer_cast<vector<string> >)(((*iterator).second)->Data());
}

// -------------------------------------------------------------------
// GetUtfStringArray
// -------------------------------------------------------------------
std::shared_ptr<vector<string> > SFSObject::GetUtfStringArray(std::shared_ptr<string> key) 
{
	return GetUtfStringArray(*key);
}

// -------------------------------------------------------------------
// GetSFSArray
// -------------------------------------------------------------------
std::shared_ptr<ISFSArray> SFSObject::GetSFSArray(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<ISFSArray>();
	}

	return (std::static_pointer_cast<ISFSArray>)((*iterator).second->Data());
}

// -------------------------------------------------------------------
// GetSFSArray
// -------------------------------------------------------------------
std::shared_ptr<ISFSArray> SFSObject::GetSFSArray(std::shared_ptr<string> key) 
{
	return GetSFSArray(*key);
}

// -------------------------------------------------------------------
// GetSFSObject
// -------------------------------------------------------------------
std::shared_ptr<ISFSObject> SFSObject::GetSFSObject(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return std::shared_ptr<ISFSObject>();
	}

	return (std::static_pointer_cast<ISFSObject>)((*iterator).second->Data());
}

// -------------------------------------------------------------------
// GetSFSObject
// -------------------------------------------------------------------
std::shared_ptr<ISFSObject> SFSObject::GetSFSObject(std::shared_ptr<string> key) 
{
	return GetSFSObject(*key);
}

// -------------------------------------------------------------------
// PutNull
// -------------------------------------------------------------------
void SFSObject::PutNull(string key)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_NULL, std::shared_ptr<void>()));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutNull
// -------------------------------------------------------------------
void SFSObject::PutNull(std::shared_ptr<string> key)
{
	PutNull(*key);
}

// -------------------------------------------------------------------
// PutBool
// -------------------------------------------------------------------
void SFSObject::PutBool(string key, std::shared_ptr<bool> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_BOOL, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutBool
// -------------------------------------------------------------------
void SFSObject::PutBool(std::shared_ptr<string> key, std::shared_ptr<bool> val)
{
	PutBool(*key, val);
}

// -------------------------------------------------------------------
// PutBool
// -------------------------------------------------------------------
void SFSObject::PutBool(string key, bool val)
{
	std::shared_ptr<bool> value (new bool());
	*value = val;
	PutBool(key, value);
}

// -------------------------------------------------------------------
// PutBool
// -------------------------------------------------------------------
void SFSObject::PutBool(std::shared_ptr<string> key, bool val)
{
	PutBool(*key, val);
}

// -------------------------------------------------------------------
// PutByte
// -------------------------------------------------------------------
void SFSObject::PutByte(string key, std::shared_ptr<unsigned char> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_BYTE, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutByte
// -------------------------------------------------------------------
void SFSObject::PutByte(std::shared_ptr<string> key, std::shared_ptr<unsigned char> val)
{
	PutByte(*key, val);
}

// -------------------------------------------------------------------
// PutByte
// -------------------------------------------------------------------
void SFSObject::PutByte(string key, unsigned char val)
{
	std::shared_ptr<unsigned char> value (new unsigned char());
	*value = val;
	PutByte(key, value);
}

// -------------------------------------------------------------------
// PutByte
// -------------------------------------------------------------------
void SFSObject::PutByte(std::shared_ptr<string> key, unsigned char val)
{
	PutByte(*key, val);
}

// -------------------------------------------------------------------
// PutShort
// -------------------------------------------------------------------
void SFSObject::PutShort(string key, std::shared_ptr<short int> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_SHORT, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutShort
// -------------------------------------------------------------------
void SFSObject::PutShort(std::shared_ptr<string> key, std::shared_ptr<short int> val)
{
	PutShort(*key, val);
}

// -------------------------------------------------------------------
// PutShort
// -------------------------------------------------------------------
void SFSObject::PutShort(string key, short int val)
{
	std::shared_ptr<short int> value (new short int());
	*value = val;
	PutShort(key, value);
}

// -------------------------------------------------------------------
// PutShort
// -------------------------------------------------------------------
void SFSObject::PutShort(std::shared_ptr<string> key, short int val)
{
	PutShort(*key, val);
}

// -------------------------------------------------------------------
// PutInt
// -------------------------------------------------------------------
void SFSObject::PutInt(string key, std::shared_ptr<long int> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_INT, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutInt
// -------------------------------------------------------------------
void SFSObject::PutInt(std::shared_ptr<string> key, std::shared_ptr<long int> val)
{
	PutInt(*key, val);
}

// -------------------------------------------------------------------
// PutInt
// -------------------------------------------------------------------
void SFSObject::PutInt(string key, long int val)
{
	std::shared_ptr<long int> value (new long int());
	*value = val;
	PutInt(key, value);
}

// -------------------------------------------------------------------
// PutInt
// -------------------------------------------------------------------
void SFSObject::PutInt(std::shared_ptr<string> key, long int val)
{
	PutInt (*key, val);
}

// -------------------------------------------------------------------
// PutLong
// -------------------------------------------------------------------
void SFSObject::PutLong(string key, std::shared_ptr<long long> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_LONG, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutLong
// -------------------------------------------------------------------
void SFSObject::PutLong(std::shared_ptr<string> key, std::shared_ptr<long long> val)
{
	PutLong(*key, val);
}

// -------------------------------------------------------------------
// PutLong
// -------------------------------------------------------------------
void SFSObject::PutLong(string key, long long val)
{
	std::shared_ptr<long long> value (new long long());
	*value = val;
	PutLong(key, value);
}

// -------------------------------------------------------------------
// PutLong
// -------------------------------------------------------------------
void SFSObject::PutLong(std::shared_ptr<string> key, long long val)
{
	PutLong(*key, val);
}

// -------------------------------------------------------------------
// PutFloat
// -------------------------------------------------------------------
void SFSObject::PutFloat(string key, std::shared_ptr<float> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_FLOAT, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutFloat
// -------------------------------------------------------------------
void SFSObject::PutFloat(std::shared_ptr<string> key, std::shared_ptr<float> val)
{
	PutFloat(*key, val);
}

// -------------------------------------------------------------------
// PutFloat
// -------------------------------------------------------------------
void SFSObject::PutFloat(string key, float val)
{
	std::shared_ptr<float> value (new float());
	*value = val;
	PutFloat(key, value);
}

// -------------------------------------------------------------------
// PutFloat
// -------------------------------------------------------------------
void SFSObject::PutFloat(std::shared_ptr<string> key, float val)
{
	PutFloat(*key, val);
}

// -------------------------------------------------------------------
// PutDouble
// -------------------------------------------------------------------
void SFSObject::PutDouble(string key, std::shared_ptr<double> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_DOUBLE, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutDouble
// -------------------------------------------------------------------
void SFSObject::PutDouble(std::shared_ptr<string> key, std::shared_ptr<double> val)
{
	PutDouble(*key, val);
}

// -------------------------------------------------------------------
// PutDouble
// -------------------------------------------------------------------
void SFSObject::PutDouble(string key, double val)
{
	std::shared_ptr<double> value (new double());
	*value = val;
	PutDouble(key, value);
}

// -------------------------------------------------------------------
// PutDouble
// -------------------------------------------------------------------
void SFSObject::PutDouble(std::shared_ptr<string> key, double val)
{
	PutDouble(*key, val);
}

// -------------------------------------------------------------------
// PutUtfString
// -------------------------------------------------------------------
void SFSObject::PutUtfString(string key, std::shared_ptr<string> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_UTF_STRING, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutUtfString
// -------------------------------------------------------------------
void SFSObject::PutUtfString(std::shared_ptr<string> key, std::shared_ptr<string> val)
{
	PutUtfString(*key, val);
}

// -------------------------------------------------------------------
// PutUtfString
// -------------------------------------------------------------------
void SFSObject::PutUtfString(string key, string val)
{
	std::shared_ptr<string> value (new string(val));
	PutUtfString(key, value);
}

// -------------------------------------------------------------------
// PutUtfString
// -------------------------------------------------------------------
void SFSObject::PutUtfString(std::shared_ptr<string> key, string val)
{
	PutUtfString(*key, val);
}

// -------------------------------------------------------------------
// PutText
// -------------------------------------------------------------------
void SFSObject::PutText(string key, std::shared_ptr<string> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper(new SFSDataWrapper(SFSDATATYPE_TEXT, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutText
// -------------------------------------------------------------------
void SFSObject::PutText(std::shared_ptr<string> key, std::shared_ptr<string> val)
{
	PutText(*key, val);
}

// -------------------------------------------------------------------
// PutText
// -------------------------------------------------------------------
void SFSObject::PutText(string key, string val)
{
	std::shared_ptr<string> value(new string(val));
	PutText(key, value);
}

// -------------------------------------------------------------------
// PutText
// -------------------------------------------------------------------
void SFSObject::PutText(std::shared_ptr<string> key, string val)
{
	PutText(*key, val);
}

// Arrays

// -------------------------------------------------------------------
// PutBoolArray
// -------------------------------------------------------------------
void SFSObject::PutBoolArray(string key, std::shared_ptr<vector<bool> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_BOOL_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutBoolArray
// -------------------------------------------------------------------
void SFSObject::PutBoolArray(std::shared_ptr<string> key, std::shared_ptr<vector<bool> > val)
{
	PutBoolArray(*key, val);
}

// -------------------------------------------------------------------
// PutByteArray
// -------------------------------------------------------------------
void SFSObject::PutByteArray(string key, std::shared_ptr<ByteArray> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_BYTE_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutByteArray
// -------------------------------------------------------------------
void SFSObject::PutByteArray(std::shared_ptr<string> key, std::shared_ptr<ByteArray> val)
{
	PutByteArray(*key, val);
}

// -------------------------------------------------------------------
// PutShortArray
// -------------------------------------------------------------------
void SFSObject::PutShortArray(string key, std::shared_ptr<vector<short int> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_SHORT_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutShortArray
// -------------------------------------------------------------------
void SFSObject::PutShortArray(std::shared_ptr<string> key, std::shared_ptr<vector<short int> > val)
{
	PutShortArray(*key, val);
}

// -------------------------------------------------------------------
// PutIntArray
// -------------------------------------------------------------------
void SFSObject::PutIntArray(string key, std::shared_ptr<vector<long int> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_INT_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutIntArray
// -------------------------------------------------------------------
void SFSObject::PutIntArray(std::shared_ptr<string> key, std::shared_ptr<vector<long int> > val)
{
	PutIntArray(*key, val);
}

// -------------------------------------------------------------------
// PutLongArray
// -------------------------------------------------------------------
void SFSObject::PutLongArray(string key, std::shared_ptr<vector<long long> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_LONG_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutLongArray
// -------------------------------------------------------------------
void SFSObject::PutLongArray(std::shared_ptr<string> key, std::shared_ptr<vector<long long> > val)
{
	PutLongArray(*key, val);
}

// -------------------------------------------------------------------
// PutFloatArray
// -------------------------------------------------------------------
void SFSObject::PutFloatArray(string key, std::shared_ptr<vector<float> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_FLOAT_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutFloatArray
// -------------------------------------------------------------------
void SFSObject::PutFloatArray(std::shared_ptr<string> key, std::shared_ptr<vector<float> > val)
{
	PutFloatArray(*key, val);
}

// -------------------------------------------------------------------
// PutDoubleArray
// -------------------------------------------------------------------
void SFSObject::PutDoubleArray(string key, std::shared_ptr<vector<double> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_DOUBLE_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutDoubleArray
// -------------------------------------------------------------------
void SFSObject::PutDoubleArray(std::shared_ptr<string> key, std::shared_ptr<vector<double> > val)
{
	PutDoubleArray(*key, val);
}

// -------------------------------------------------------------------
// PutUtfStringArray
// -------------------------------------------------------------------
void SFSObject::PutUtfStringArray(string key, std::shared_ptr<vector<string> > val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_UTF_STRING_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutUtfStringArray
// -------------------------------------------------------------------
void SFSObject::PutUtfStringArray(std::shared_ptr<string> key, std::shared_ptr<vector<string> > val)
{
	PutUtfStringArray(*key, val);
}

// -------------------------------------------------------------------
// PutSFSArray
// -------------------------------------------------------------------
void SFSObject::PutSFSArray(string key, std::shared_ptr<ISFSArray> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_SFS_ARRAY, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutSFSArray
// -------------------------------------------------------------------
void SFSObject::PutSFSArray(std::shared_ptr<string> key, std::shared_ptr<ISFSArray> val)
{
	PutSFSArray(*key, val);
}

// -------------------------------------------------------------------
// PutSFSObject
// -------------------------------------------------------------------
void SFSObject::PutSFSObject(string key, std::shared_ptr<ISFSObject> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_SFS_OBJECT, (std::static_pointer_cast<void>)(val)));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutSFSObject
// -------------------------------------------------------------------
void SFSObject::PutSFSObject(std::shared_ptr<string> key, std::shared_ptr<ISFSObject> val)
{
	PutSFSObject(*key, val);
}

// -------------------------------------------------------------------
// Put
// -------------------------------------------------------------------
void SFSObject::Put(string key, std::shared_ptr<SFSDataWrapper> val)
{
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, val));
}

// -------------------------------------------------------------------
// Put
// -------------------------------------------------------------------
void SFSObject::Put(std::shared_ptr<string> key, std::shared_ptr<SFSDataWrapper> val)
{
	Put(*key, val);
}

// -------------------------------------------------------------------
// ContainsKey
// -------------------------------------------------------------------
bool SFSObject::ContainsKey(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator == dataHolder->end())
	{
		return false;
	}

	return true;
}

// -------------------------------------------------------------------
// ContainsKey
// -------------------------------------------------------------------
bool SFSObject::ContainsKey(std::shared_ptr<string> key)
{
	return ContainsKey(*key);
}

// -------------------------------------------------------------------
// GetClass
// -------------------------------------------------------------------
std::shared_ptr<void> SFSObject::GetClass(string key)
{
	if (!ContainsKey(key))
		return NULL;

	std::shared_ptr<SFSDataWrapper> wrapper = dataHolder->at(key);

	if (wrapper->Data() != NULL)
	{
		return wrapper->Data();
	}

	return NULL;
}

// -------------------------------------------------------------------
// GetClass
// -------------------------------------------------------------------
std::shared_ptr<void> SFSObject::GetClass(std::shared_ptr<string> key) 
{
	return GetClass(*key);
}

// -------------------------------------------------------------------
// GetDump
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetDump(bool format)
{
	if (format == false)
	{
		return Dump();
	}

	return DefaultObjectDumpFormatter::PrettyPrintDump(Dump());
}

// -------------------------------------------------------------------
// GetDump
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetDump()
{
	return GetDump(true);
}

// -------------------------------------------------------------------
// GetHexDump
// -------------------------------------------------------------------
std::shared_ptr<string> SFSObject::GetHexDump()
{
	return DefaultObjectDumpFormatter::HexDump(this->ToBinary());
}

// -------------------------------------------------------------------
// GetKeys
// -------------------------------------------------------------------
std::shared_ptr<vector<string> > SFSObject::GetKeys()
{
	std::shared_ptr<vector<string> > keyList (new vector<string>());

	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	for(iterator = dataHolder->begin(); iterator != dataHolder->end(); ++iterator)
	{
		keyList->push_back(iterator->first);
	}

	return keyList;
}

// -------------------------------------------------------------------
// IsNull
// -------------------------------------------------------------------
bool SFSObject::IsNull(string key)
{
	if (!ContainsKey(key))
		return true;

	std::shared_ptr<SFSDataWrapper> wrapper = dataHolder->at(key);
	return (wrapper->Type() == (int)SFSDataType::SFSDATATYPE_NULL || wrapper->Data() == NULL);
}

// -------------------------------------------------------------------
// IsNull
// -------------------------------------------------------------------
bool SFSObject::IsNull(std::shared_ptr<string> key)
{
	return IsNull(*key);
}

// -------------------------------------------------------------------
// PutClass
// -------------------------------------------------------------------
void SFSObject::PutClass(string key, std::shared_ptr<void> val)
{
	std::shared_ptr<SFSDataWrapper> wrapper (new SFSDataWrapper(SFSDATATYPE_CLASS, val));
	dataHolder->insert(pair<string, std::shared_ptr<SFSDataWrapper> >(key, wrapper));
}

// -------------------------------------------------------------------
// PutClass
// -------------------------------------------------------------------
void SFSObject::PutClass(std::shared_ptr<string> key, std::shared_ptr<void> val)
{
	PutClass(*key, val);
}

// -------------------------------------------------------------------
// RemoveElement
// -------------------------------------------------------------------
void SFSObject::RemoveElement(string key)
{
	map<string, std::shared_ptr<SFSDataWrapper> >::iterator iterator;
	iterator = dataHolder->find(key);
	if (iterator != dataHolder->end())
	{
		dataHolder->erase(iterator);
	}
}

// -------------------------------------------------------------------
// RemoveElement
// -------------------------------------------------------------------
void SFSObject::RemoveElement(std::shared_ptr<string> key)
{
	RemoveElement(*key);
}

// -------------------------------------------------------------------
// Size
// -------------------------------------------------------------------
long int SFSObject::Size()
{
	return (long int)dataHolder->size();
}

// -------------------------------------------------------------------
// ToBinary
// -------------------------------------------------------------------
std::shared_ptr<ByteArray> SFSObject::ToBinary()
{
	return serializer->Object2Binary(shared_from_this());
}

}	// namespace Data
}	// namespace Entities
}	// namespace Sfs2X

