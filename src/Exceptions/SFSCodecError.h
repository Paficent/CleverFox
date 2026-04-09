#include <memory>
#include <stdexcept>
#include <cstdint>
// ===================================================================
//
// Description		
//		Contains the definition of SFSCodecError
//
// Revision history
//		Date			Description
//		30-Nov-2012		First version
//
// ===================================================================
#ifndef __SFSCodecError__
#define __SFSCodecError__


#if defined(_MSC_VER)
#pragma warning(disable:4786)			// STL library: disable warning 4786; this warning is generated due to a Microsoft bug
#endif
#include <string>						// STL library: string object
using namespace std;					// STL library: declare the STL namespace

namespace Sfs2X {
namespace Exceptions {

	// ------------------------------------------------------------------- 
	// Class SFSCodecError
	// -------------------------------------------------------------------
	class SFSCodecError : public std::runtime_error
	{
	public:

		// -------------------------------------------------------------------
		// Public methods
		// -------------------------------------------------------------------
		
		SFSCodecError(std::shared_ptr<string> message);
		const char* what() const noexcept override { return message ? message->c_str() : ""; }
		std::shared_ptr<string> Message() {return message;};
		~SFSCodecError () throw () {};
		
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

		std::shared_ptr<string> message;
	};

}	// namespace Exceptions
}	// namespace Sfs2X

#endif
