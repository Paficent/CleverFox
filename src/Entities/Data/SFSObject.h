#include <memory>
#include <stdexcept>
#include <cstdint>
// ===================================================================
//
// Description		
//		Contains the definition of SFSObject
//
// Revision history
//		Date			Description
//		30-Nov-2012		First version
//
// ===================================================================
#ifndef __SFSObject__
#define __SFSObject__

#include "../../Protocol/Serialization/DefaultObjectDumpFormatter.h"
#include "../../Protocol/Serialization/DefaultSFSDataSerializer.h"
#include "ISFSObject.h"
#include "../../Util/StringFormatter.h"

#if defined(_MSC_VER)
#pragma warning(disable:4786)			// STL library: disable warning 4786; this warning is generated due to a Microsoft bug
#endif
#include <string>						// STL library: string object
#include <map>							// STL library: map object
using namespace std;					// STL library: declare the STL namespace

using namespace Sfs2X::Exceptions;
using namespace Sfs2X::Protocol::Serialization;
using namespace Sfs2X::Util;

namespace Sfs2X {
namespace Entities {
namespace Data {

	/// <summary>
	/// SFSObject
	/// </summary>
	/// <remarks>
	/// <b>SFSObject</b> is used from server and client side to exchange data. It can be thought of a specialized Dictionary/Map object that can contain any type of data. <br/>
	/// The advantage of using SFSObject is that you can fine tune the way your data will be transmitted over the network.<br/>
	/// For instance, a number like 100 can be transmitted as a normal <b>integer</b> (which takes 32 bits) but also a <b>short</b> (16 bit) or even a <b>byte</b> (8 bit)
	/// <para/>
	/// <b>SFSObject</b> supports many primitive data types and related arrays of primitives. It also allows to serialize class instances and rebuild them on the Java side. <br/>
	/// This is explained in greater detail in a separate document.
	/// </remarks>
	/// <seealso cref="SFSArray"/>
	class DLLImportExport SFSObject : public ISFSObject, public std::enable_shared_from_this<SFSObject>
	{
	public:

		// -------------------------------------------------------------------
		// Public methods
		// -------------------------------------------------------------------
		
		/// <summary>
		/// Alternative static constructor that builds an SFSObject populated with the data found in the passed Object
		/// </summary>
		/// <param name="o">
		/// A void pointer
		/// </param>
		/// <returns>
		/// Pointer to a <see cref="SFSObject"/> instance
		/// </returns>
		static std::shared_ptr<SFSObject> NewFromObject(std::shared_ptr<void> o);

		/// <summary>
		/// Alternative static constructor that builds an SFSObject from a valid SFSObject binary representation
		/// </summary>
		/// <param name="ba">
		/// Pointer to a <see cref="ByteArray"/> instance
		/// </param>
		/// <returns>
		/// Pointer to a <see cref="SFSObject"/> instance
		/// </returns>
		static std::shared_ptr<SFSObject> NewFromBinaryData(std::shared_ptr<ByteArray> ba);

		/// <summary>
		/// Alternative static constructor
		/// </summary>
		/// <returns>
		/// Pointer to a <see cref="SFSObject"/> instance
		/// </returns>
		static std::shared_ptr<SFSObject> NewInstance();

		/// <summary>
        /// 
        /// </summary>
        /// <summary>
        /// 
        /// </summary>
		SFSObject();
		virtual ~SFSObject();

		std::shared_ptr<SFSDataWrapper> GetData(string key);
		std::shared_ptr<SFSDataWrapper> GetData(std::shared_ptr<string> key);
		//T GetValue<T>(string key);
		std::shared_ptr<bool> GetBool(string key);
		std::shared_ptr<bool> GetBool(std::shared_ptr<string> key);
		std::shared_ptr<unsigned char> GetByte(string key);
		std::shared_ptr<unsigned char> GetByte(std::shared_ptr<string> key);
		std::shared_ptr<short int> GetShort(string key);
		std::shared_ptr<short int> GetShort(std::shared_ptr<string> key);
		std::shared_ptr<long int> GetInt(string key);
		std::shared_ptr<long int> GetInt(std::shared_ptr<string> key);
		std::shared_ptr<long long> GetLong(string key);
		std::shared_ptr<long long> GetLong(std::shared_ptr<string> key);
		std::shared_ptr<float> GetFloat(string key);
		std::shared_ptr<float> GetFloat(std::shared_ptr<string> key);
		std::shared_ptr<double> GetDouble(string key);
		std::shared_ptr<double> GetDouble(std::shared_ptr<string> key);
		std::shared_ptr<string> GetUtfString(string key);
		std::shared_ptr<string> GetUtfString(std::shared_ptr<string> key);
		std::shared_ptr<string> GetText(string key);
		std::shared_ptr<string> GetText(std::shared_ptr<string> key);
		std::shared_ptr<vector<unsigned char> > GetArray(string key);
		std::shared_ptr<vector<unsigned char> > GetArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<bool> > GetBoolArray(string key);
		std::shared_ptr<vector<bool> > GetBoolArray(std::shared_ptr<string> key);
		std::shared_ptr<ByteArray> GetByteArray(string key);
		std::shared_ptr<ByteArray> GetByteArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<short int> > GetShortArray(string key);
		std::shared_ptr<vector<short int> > GetShortArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<long int> > GetIntArray(string key);
		std::shared_ptr<vector<long int> > GetIntArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<long long> > GetLongArray(string key);
		std::shared_ptr<vector<long long> > GetLongArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<float> > GetFloatArray(string key);
		std::shared_ptr<vector<float> > GetFloatArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<double> > GetDoubleArray(string key);
		std::shared_ptr<vector<double> > GetDoubleArray(std::shared_ptr<string> key);
		std::shared_ptr<vector<string> > GetUtfStringArray(string key);
		std::shared_ptr<vector<string> > GetUtfStringArray(std::shared_ptr<string> key);
		std::shared_ptr<ISFSArray> GetSFSArray(string key);
		std::shared_ptr<ISFSArray> GetSFSArray(std::shared_ptr<string> key);
		std::shared_ptr<ISFSObject> GetSFSObject(string key);
		std::shared_ptr<ISFSObject> GetSFSObject(std::shared_ptr<string> key);

		void PutNull(string key);
		void PutNull(std::shared_ptr<string> key);
		void PutBool(string key, std::shared_ptr<bool> val);
		void PutBool(std::shared_ptr<string> key, std::shared_ptr<bool> val);
		void PutBool(string key, bool val);
		void PutBool(std::shared_ptr<string> key, bool val);
		void PutByte(string key, std::shared_ptr<unsigned char> val);
		void PutByte(std::shared_ptr<string> key, std::shared_ptr<unsigned char> val);
		void PutByte(string key, unsigned char val);
		void PutByte(std::shared_ptr<string> key, unsigned char val);
		void PutShort(string key, std::shared_ptr<short int> val);
		void PutShort(std::shared_ptr<string> key, std::shared_ptr<short int> val);
		void PutShort(string key, short int val);
		void PutShort(std::shared_ptr<string> key, short int val);
		void PutInt(string key, std::shared_ptr<long int> val);
		void PutInt(std::shared_ptr<string> key, std::shared_ptr<long int> val);
		void PutInt(string key, long int val);
		void PutInt(std::shared_ptr<string> key, long int val);
		void PutLong(string key, std::shared_ptr<long long> val);
		void PutLong(std::shared_ptr<string> key, std::shared_ptr<long long> val);
		void PutLong(string key, long long val);
		void PutLong(std::shared_ptr<string> key, long long val);
		void PutFloat(string key, std::shared_ptr<float> val);
		void PutFloat(std::shared_ptr<string> key, std::shared_ptr<float> val);
		void PutFloat(string key, float val);
		void PutFloat(std::shared_ptr<string> key, float val);
		void PutDouble(string key, std::shared_ptr<double> val);
		void PutDouble(std::shared_ptr<string> key, std::shared_ptr<double> val);
		void PutDouble(string key, double val);
		void PutDouble(std::shared_ptr<string> key, double val);
		void PutUtfString(string key, std::shared_ptr<string> val);
		void PutUtfString(std::shared_ptr<string> key, std::shared_ptr<string> val);
		void PutUtfString(string key, string val);
		void PutUtfString(std::shared_ptr<string> key, string val);
		void PutText(string key, std::shared_ptr<string> val);
		void PutText(std::shared_ptr<string> key, std::shared_ptr<string> val);
		void PutText(string key, string val);
		void PutText(std::shared_ptr<string> key, string val);

		void PutBoolArray(string key, std::shared_ptr<vector<bool> > val);
		void PutBoolArray(std::shared_ptr<string> key, std::shared_ptr<vector<bool> > val);
		void PutByteArray(string key, std::shared_ptr<ByteArray> val);
		void PutByteArray(std::shared_ptr<string> key, std::shared_ptr<ByteArray> val);
		void PutShortArray(string key, std::shared_ptr<vector<short int> > val);
		void PutShortArray(std::shared_ptr<string> key, std::shared_ptr<vector<short int> > val);
		void PutIntArray(string key, std::shared_ptr<vector<long int> > val);
		void PutIntArray(std::shared_ptr<string> key, std::shared_ptr<vector<long int> > val);
		void PutLongArray(string key, std::shared_ptr<vector<long long> > val);
		void PutLongArray(std::shared_ptr<string> key, std::shared_ptr<vector<long long> > val);
		void PutFloatArray(string key, std::shared_ptr<vector<float> > val);
		void PutFloatArray(std::shared_ptr<string> key, std::shared_ptr<vector<float> > val);
		void PutDoubleArray(string key, std::shared_ptr<vector<double> > val);
		void PutDoubleArray(std::shared_ptr<string> key, std::shared_ptr<vector<double> > val);
		void PutUtfStringArray(string key, std::shared_ptr<vector<string> > val);
		void PutUtfStringArray(std::shared_ptr<string> key, std::shared_ptr<vector<string> > val);
		void PutSFSArray(string key, std::shared_ptr<ISFSArray> val);
		void PutSFSArray(std::shared_ptr<string> key, std::shared_ptr<ISFSArray> val);
		void PutSFSObject(string key, std::shared_ptr<ISFSObject> val);
		void PutSFSObject(std::shared_ptr<string> key, std::shared_ptr<ISFSObject> val);

		void Put(string key, std::shared_ptr<SFSDataWrapper> val);
		void Put(std::shared_ptr<string> key, std::shared_ptr<SFSDataWrapper> val);
		bool ContainsKey(string key);
		bool ContainsKey(std::shared_ptr<string> key);
		std::shared_ptr<void> GetClass(string key);
		std::shared_ptr<void> GetClass(std::shared_ptr<string> key);
		std::shared_ptr<string> GetDump(bool format); 
		std::shared_ptr<string> GetDump();
		std::shared_ptr<string> GetHexDump();

		std::shared_ptr<vector<string> > GetKeys();
		bool IsNull(std::shared_ptr<string> key);
		bool IsNull(string key);
		void PutClass(string key, std::shared_ptr<void> val);
		void PutClass(std::shared_ptr<string> key, std::shared_ptr<void> val);
        void RemoveElement(string key);
        void RemoveElement(std::shared_ptr<string> key);
		long int Size();
		std::shared_ptr<ByteArray> ToBinary();

		// -------------------------------------------------------------------
		// Public members
		// -------------------------------------------------------------------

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

		std::shared_ptr<string> Dump();

		// -------------------------------------------------------------------
		// Private members
		// -------------------------------------------------------------------

		std::shared_ptr<map<string, std::shared_ptr<SFSDataWrapper> > > dataHolder;
		std::shared_ptr<ISFSDataSerializer> serializer;
	};

}	// namespace Data
}	// namespace Entities
}	// namespace Sfs2X

#endif
