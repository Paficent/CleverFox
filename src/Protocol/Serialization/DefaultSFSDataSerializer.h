#include <memory>
#include <stdexcept>
#include <cstdint>
// ===================================================================
//
// Description		
//		Contains the definition of DefaultSFSDataSerializer
//
// Revision history
//		Date			Description
//		30-Nov-2012		First version
//
// ===================================================================
#ifndef __DefaultSFSDataSerializer__
#define __DefaultSFSDataSerializer__

#include "ISFSDataSerializer.h"
#include "../../Entities/Data/ISFSObject.h"
#include "../../Entities/Data/ISFSArray.h"
#include "../../Entities/Data/SFSObject.h"
#include "../../Entities/Data/SFSArray.h"
#include "../../Entities/Data/SFSDataType.h"
#include "../../Util/ByteArray.h"
#include "../../Exceptions/SFSCodecError.h"
#include "../../Util/StringFormatter.h"


#if defined(_MSC_VER)
#pragma warning(disable:4786)			// STL library: disable warning 4786; this warning is generated due to a Microsoft bug
#endif
#include <string>						// STL library: string object
#include <vector>						// STL library: vector object
#include <map>							// STL library: map object
using namespace std;					// STL library: declare the STL namespace

using namespace Sfs2X::Entities::Data;
using namespace Sfs2X::Util;
using namespace Sfs2X::Exceptions;

namespace Sfs2X {
namespace Protocol {
namespace Serialization {

	// -------------------------------------------------------------------
	// Class DefaultSFSDataSerializer
	// -------------------------------------------------------------------
	class DefaultSFSDataSerializer : public ISFSDataSerializer
	{
	public:

		// -------------------------------------------------------------------
		// Public methods
		// -------------------------------------------------------------------

		static std::shared_ptr<DefaultSFSDataSerializer> Instance();

		DefaultSFSDataSerializer();
		virtual ~DefaultSFSDataSerializer();

		// SFSObject ==> Binary

		std::shared_ptr<ByteArray> Object2Binary(std::shared_ptr<ISFSObject> obj);

		// SFSArray ==> Binary

		std::shared_ptr<ByteArray> Array2Binary(std::shared_ptr<ISFSArray> arrayobj);

		// Binary ==> SFSObject

		std::shared_ptr<ISFSObject> Binary2Object(std::shared_ptr<ByteArray> data);

		// Binary ==> SFSArray

		std::shared_ptr<ISFSArray> Binary2Array(std::shared_ptr<ByteArray> data);


		// -------------------------------------------------------------------
		// Public members
		// -------------------------------------------------------------------

		static std::shared_ptr<string> CLASS_MARKER_KEY;
		static std::shared_ptr<string> CLASS_FIELDS_KEY;
		static std::shared_ptr<string> FIELD_NAME_KEY;
		static std::shared_ptr<string> FIELD_VALUE_KEY;

	protected:

		// -------------------------------------------------------------------
		// Protected methods
		// -------------------------------------------------------------------

		// -------------------------------------------------------------------
		// Protected members
		// -------------------------------------------------------------------
	
	private:

		// -------------------------------------------------------------------
		// Private methods
		// -------------------------------------------------------------------

		std::shared_ptr<ByteArray> Obj2bin(std::shared_ptr<ISFSObject> obj, std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<ByteArray> Arr2bin(std::shared_ptr<ISFSArray> arrayobj, std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<ISFSObject> DecodeSFSObject(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<ISFSArray> DecodeSFSArray(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<ByteArray> EncodeObject(std::shared_ptr<ByteArray> buffer, int typeId, std::shared_ptr<void> data);

		/*
	 	* The buffer pointer (position) must located on the 1st byte of the object to decode
	 	* Throws SFSCodecException
	 	*/
		std::shared_ptr<SFSDataWrapper> DecodeObject(std::shared_ptr<ByteArray> buffer);

		// Binary Entities Decoding Methods

		std::shared_ptr<SFSDataWrapper> BinDecode_NULL(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_BOOL(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_BYTE(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_SHORT(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_INT(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_LONG(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_FLOAT(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_DOUBLE(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_UTF_STRING(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_TEXT(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_BOOL_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_BYTE_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_SHORT_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_INT_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_LONG_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_FLOAT_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_DOUBLE_ARRAY(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<SFSDataWrapper> BinDecode_UTF_STRING_ARRAY(std::shared_ptr<ByteArray> buffer);
		int32_t GetTypedArraySize(std::shared_ptr<ByteArray> buffer);

		// Binary Entities Encoding Methods

		std::shared_ptr<ByteArray> BinEncode_NULL(std::shared_ptr<ByteArray> buffer);
		std::shared_ptr<ByteArray> BinEncode_BOOL(std::shared_ptr<ByteArray> buffer, std::shared_ptr<bool> val);
		std::shared_ptr<ByteArray> BinEncode_BYTE(std::shared_ptr<ByteArray> buffer, std::shared_ptr<unsigned char> val);
		std::shared_ptr<ByteArray> BinEncode_SHORT(std::shared_ptr<ByteArray> buffer, std::shared_ptr<short int> val);
		std::shared_ptr<ByteArray> BinEncode_INT(std::shared_ptr<ByteArray> buffer, std::shared_ptr<long int> val);
		std::shared_ptr<ByteArray> BinEncode_LONG(std::shared_ptr<ByteArray> buffer, std::shared_ptr<long long> val);
		std::shared_ptr<ByteArray> BinEncode_FLOAT(std::shared_ptr<ByteArray> buffer, std::shared_ptr<float> val);
		std::shared_ptr<ByteArray> BinEncode_DOUBLE(std::shared_ptr<ByteArray> buffer, std::shared_ptr<double> val);
		std::shared_ptr<ByteArray> BinEncode_INT(std::shared_ptr<ByteArray> buffer, std::shared_ptr<double> val);
		std::shared_ptr<ByteArray> BinEncode_UTF_STRING(std::shared_ptr<ByteArray> buffer, std::shared_ptr<string> val);
		std::shared_ptr<ByteArray> BinEncode_TEXT(std::shared_ptr<ByteArray> buffer, std::shared_ptr<string> val);
		std::shared_ptr<ByteArray> BinEncode_BOOL_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<bool> > val);
		std::shared_ptr<ByteArray> BinEncode_BYTE_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<ByteArray> val);
		std::shared_ptr<ByteArray> BinEncode_SHORT_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<short int> > val);
		std::shared_ptr<ByteArray> BinEncode_INT_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<long int> > val);
		std::shared_ptr<ByteArray> BinEncode_LONG_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<long long> > val);
		std::shared_ptr<ByteArray> BinEncode_FLOAT_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<float> > val);
		std::shared_ptr<ByteArray> BinEncode_DOUBLE_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<double> > val);
		std::shared_ptr<ByteArray> BinEncode_UTF_STRING_ARRAY(std::shared_ptr<ByteArray> buffer, std::shared_ptr<vector<string> > val);
		std::shared_ptr<ByteArray> EncodeSFSObjectKey(std::shared_ptr<ByteArray> buffer, std::shared_ptr<string> val);

		/*
		* Returns the same buffer
		* (could be used also to create copies)
		*/
		std::shared_ptr<ByteArray> AddData(std::shared_ptr<ByteArray> buffer, std::shared_ptr<ByteArray> newData);

		// -------------------------------------------------------------------
		// Private members
		// -------------------------------------------------------------------

		static std::shared_ptr<DefaultSFSDataSerializer> instance;
	};

}	// namespace Serialization
}	// namespace Protocol
}	// namespace Sfs2X

#endif
