#include <memory>
#include <stdexcept>
#include <cstdint>
// ===================================================================
//
// Description		
//		Contains the definition of SFSDataWrapper
//
// Revision history
//		Date			Description
//		30-Nov-2012		First version
//
// ===================================================================
#ifndef __SFSDataWrapper__
#define __SFSDataWrapper__

#include "SFSDataType.h"
#include "../../Util/Common.h"


#if defined(_MSC_VER)
#pragma warning(disable:4786)			// STL library: disable warning 4786; this warning is generated due to a Microsoft bug
#endif
#include <string>						// STL library: string object
#include <map>							// STL library: map object
#include <vector>						// STL library: vector object
using namespace std;					// STL library: declare the STL namespace

namespace Sfs2X {
namespace Entities {
namespace Data {

	/// <summary>
	/// A wrapper object used by SFSObject and SFSArray to encapsulate data and relative types
	/// </summary>
	class DLLImportExport SFSDataWrapper
	{
	public:

		// -------------------------------------------------------------------
		// Public methods
		// -------------------------------------------------------------------

		SFSDataWrapper(long int type, std::shared_ptr<void> data);
		SFSDataWrapper(SFSDataType tp, std::shared_ptr<void> data);
		~SFSDataWrapper();

		long int Type();
		std::shared_ptr<void> Data();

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
		
		// -------------------------------------------------------------------
		// Private members
		// -------------------------------------------------------------------

		long int type;
		std::shared_ptr<void> data;
	};

}	// namespace Data
}	// namespace Entities
}	// namespace Sfs2X

#endif
