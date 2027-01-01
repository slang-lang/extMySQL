
// Header
#include "Types.h"

// Library includes

// Project includes

// Namespace declarations


namespace Mysql {


MysqlConnectionMap mMysqlConnections;
int mNumMysqlConnections = 0;

MysqlResultMap mMysqlResults;
int mNumMysqlResults = 0;

MysqlUnbufferedResultMap mMysqlUnbufferedResults;


void closeAll()
{
	for ( auto& result : mMysqlResults ) {
		mysql_free_result( result.second );
	}
	mMysqlResults.clear();
	mMysqlUnbufferedResults.clear();

	for ( auto& connection : mMysqlConnections ) {
		mysql_close( connection.second );
	}
	mMysqlConnections.clear();
}

void closeConnection( int handle )
{
	for ( const auto& unbuffered : mMysqlUnbufferedResults ) {
		if ( unbuffered.second == handle ) {
			auto& result = mMysqlResults[unbuffered.first];

			mysql_free_result( result );
			result = nullptr;
		}
	}

	mysql_close( mMysqlConnections[handle] );
	mMysqlConnections[handle] = nullptr;
}

int currentRowIndex( MYSQL_RES* result )
{
	if ( result->data == nullptr ) {
		// unbuffered results don't know their rows
		return 0;
	}

	const auto* current = mysql_row_tell( result );

	int index = 0;
	for ( const auto* row = result->data->data; row != nullptr && row != current; row = row->next ) {
		++index;
	}

	return index;
}


}
