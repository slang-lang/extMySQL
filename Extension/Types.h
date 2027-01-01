
#ifndef Extensions_Mysql_Types_h
#define Extensions_Mysql_Types_h


// Library includes
#include <map>
#include <mysql.h>

// Project includes

// Forward declarations

// Namespace declarations


namespace Mysql {

typedef std::map<int /*connection handle*/, MYSQL*> MysqlConnectionMap;
typedef std::map<int /*result handle*/, MYSQL_RES*> MysqlResultMap;

extern MysqlConnectionMap mMysqlConnections;
extern int mNumMysqlConnections;

extern MysqlResultMap mMysqlResults;
extern int mNumMysqlResults;

// unbuffered results (mysql_use_result) still access their connection, so they must not outlive it
using MysqlUnbufferedResultMap = std::map<int /*result handle*/, int /*connection handle*/>;

extern MysqlUnbufferedResultMap mMysqlUnbufferedResults;

void closeAll();
void closeConnection( int handle );
int currentRowIndex( MYSQL_RES* result );

}


#endif
