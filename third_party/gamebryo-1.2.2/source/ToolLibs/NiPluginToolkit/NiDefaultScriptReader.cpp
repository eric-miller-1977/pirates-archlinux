// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com


#include "NiString.h"
#include "NiStringTokenizer.h"
#include "NiScriptInfo.h"
#include "NiPluginInfo.h"
#include "NiParameterInfo.h"
#include "NiDefaultScriptReader.h"
#include "NiExportPluginInfo.h"
#include "NiImportPluginInfo.h"
#include "NiViewerPluginInfo.h"
/// Format:
///    Script("SCRIPT_NAME","TYPE")
///    {
///        Plugin("PLUGIN_CLASSNAME","PLUGIN_NAME","PLUGIN_VERSION","PLUGIN_TYPE")
///        {
///            Parameter("PARAM_KEY", "PARAM_VALUE");
///            ...
///        }
///        ...
///  
//---------------------------------------------------------------------------
/// Takes an input character script and creates the ScriptInfo object
/// from it.

#define SEARCH_FOR_SCRIPT 0
#define GET_SCRIPT_NAME 1
#define SEARCH_FOR_OPEN_SCRIPT 2
#define SEARCH_FOR_CLOSE_SCRIPT 3
#define SEARCH_FOR_PLUGIN 4
#define GET_PLUGIN_CLASS 5
#define GET_PLUGIN_NAME 6
#define GET_PLUGIN_VERSION 7
#define GET_PLUGIN_TYPE 8
#define SEARCH_FOR_OPEN_PLUGIN 9
#define SEARCH_FOR_CLOSE_PLUGIN 10
#define SEARCH_FOR_PARAM 11
#define GET_PARAM_KEY 12
#define GET_PARAM_VALUE 13
#define PARSE_ERROR 14
#define SCRIPT_COMPLETED 15
#define GET_SCRIPT_TYPE 16

NiScriptInfo* NiDefaultScriptReader::Parse(const char* pcScript, NiString& strErrors)
{
    int state = SEARCH_FOR_SCRIPT;
    NiStringTokenizer kTokenizer(pcScript);
    
    NiScriptInfo* pkScript = NULL;
    NiPluginInfoPtr spPlugin = NULL;
    NiParameterInfoPtr spParam = NULL;
    NiString strClassName;
    NiString strName;
    NiString strVersion;

    while(!kTokenizer.IsEmpty() && state != SCRIPT_COMPLETED)
    {
       NiString strTemp;
       switch(state)
       {
           case SEARCH_FOR_SCRIPT:
               {
                   strTemp = kTokenizer.GetNextToken("\t \n\x00D");
                   if (strTemp.EqualsNoCase("SCRIPT"))
                   {
                       if (pkScript != NULL)
                           delete pkScript;

                       pkScript = new NiScriptInfo();
                       state = GET_SCRIPT_NAME;
                   }
                   else
                   {
                       strErrors.Concatenate("Could not find 'Script' tag!\n");
                       state = PARSE_ERROR;
                   }
               }
               break;
           case GET_SCRIPT_NAME:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \x00D");
                   
                   // Eat the beginning parenthesis
                   if(kTokenizer.Consume("(") != 1 && !kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find '(' tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   // Eat all whitespaces
                   kTokenizer.Consume("\t \x00D");
                   // Get the name
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1);
                   }
                   pkScript->SetName(strTemp);
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \x00D");

                   // Eat the ending parenthesis
                   if(kTokenizer.Consume(",") != 1 && !kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find ',' for the type tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   kTokenizer.Consume("\t \n\x00D");
                   state = GET_SCRIPT_TYPE;
               }
               break;
           case GET_SCRIPT_TYPE:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \x00D");
                   
                   // Get the type
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1);
                   }
                   pkScript->SetType(strTemp);
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \x00D");

                   // Eat the ending parenthesis
                   if(kTokenizer.Consume(")") != 1 && !kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find ')' tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   kTokenizer.Consume("\t \n\x00D");
                   state = SEARCH_FOR_OPEN_SCRIPT;
               }
               break;
           case SEARCH_FOR_OPEN_SCRIPT:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   // Eat the beginning bracket
                   if (kTokenizer.Consume("{") == 1)
                   {
                       state = SEARCH_FOR_PLUGIN;
                       // Eat all whitespaces
                       kTokenizer.Consume("\t \n\x00D");
                   }
                   else
                   {
                       char szBuffer[1024];
                       strncpy(szBuffer, kTokenizer.Peek(), 10);

                      strErrors.Concatenate("OPEN SCRIPT::Could not find '{' tag!\n");
                      strErrors.Concatenate("STRING**");
                      strErrors.Concatenate(szBuffer);
                      strErrors.Concatenate("**STRING\n");

                      char cFirst = szBuffer[0];
                      sprintf(szBuffer, "Char %d Tab %d NewLine %d\n", cFirst, '\t', '\n');
                      strErrors.Concatenate(szBuffer);

                      strErrors.Concatenate("FOOFOO\n");
                      state = PARSE_ERROR;
                      break;
                   }
               }
               break;
           case SEARCH_FOR_CLOSE_SCRIPT:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   // Eat the beginning bracket
                   if (kTokenizer.Consume("}") == 1)
                   {
                       state = SCRIPT_COMPLETED;
                   }
                   else
                   {
                      strErrors.Concatenate("Could not find '}' tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }
               }
               break;
           case SEARCH_FOR_PLUGIN:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcPlugin = kTokenizer.Peek();

                   // Peek and see if we have a Plugin
                   if (_strnicmp(pcPlugin, "Plugin", 6) == 0)
                   {
                      kTokenizer.Consume(6);
                      state = GET_PLUGIN_CLASS;
                   }
                   else
                   {
                      state = SEARCH_FOR_CLOSE_SCRIPT;
                   }                   
               }
               break;
           case GET_PLUGIN_CLASS:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   if (kTokenizer.Consume("(") != 1 || kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin class name!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1); 
                   }

                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin class name!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   strClassName = strTemp;
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(",") != 1)
                   {
                      strErrors.Concatenate("Could not find ',' after Plugin class name!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   state = GET_PLUGIN_NAME;
               }
               break;
           case GET_PLUGIN_NAME:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                      strTemp = kTokenizer.GetNextToken("\"");
                      kTokenizer.Consume(1);   
                   }

                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin user name!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   strName = strTemp;
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(",") != 1)
                   {
                      strErrors.Concatenate("Could not find ',' after Plugin user name!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n");
                   state = GET_PLUGIN_VERSION;
               }
               break;
           case GET_PLUGIN_VERSION:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                      strTemp = kTokenizer.GetNextToken("\"");
                      kTokenizer.Consume(1);     
                   }

                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin version!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   strVersion = strTemp;
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(",") != 1)
                   {
                      strErrors.Concatenate("Could not find ',' after Plugin version!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   state = GET_PLUGIN_TYPE;
               }
               break;
           case GET_PLUGIN_TYPE:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1);                   
                   }
                   
                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin type!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   spPlugin = CreateByType(strClassName, strName, strVersion, strTemp);
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(")") != 1)
                   {
                      strErrors.Concatenate("Could not find ')' after Plugin type!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   state = SEARCH_FOR_OPEN_PLUGIN;
               }
               break;
           case SEARCH_FOR_OPEN_PLUGIN:
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   // Eat the beginning bracket
                   if (kTokenizer.Consume("{") == 1)
                   {
                       state = SEARCH_FOR_PARAM;
                       // Eat all whitespaces
                       kTokenizer.Consume("\t \n\x00D");
                   }
                   else
                   {
                      strErrors.Concatenate("Could not find '{' tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }
               break;
           case SEARCH_FOR_CLOSE_PLUGIN:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   // Eat the beginning bracket
                   if (kTokenizer.Consume("}") == 1)
                   {
                       pkScript->AddPluginInfo(spPlugin);
                       state = SEARCH_FOR_PLUGIN;
                       // Eat all whitespaces
                       kTokenizer.Consume("\t \n\x00D");
                   }
                   else
                   {
                      strErrors.Concatenate("Could not find '}' tag!\n");
                      state = PARSE_ERROR;
                      break;
                   }
               }
               break;
           case SEARCH_FOR_PARAM :
               {
                  // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcPlugin = kTokenizer.Peek();
                   const char* pcParam = "Parameter";
                   // Peek and see if we have a Plugin
                   if (_strnicmp(pcPlugin, pcParam, strlen(pcParam)) == 0)
                   {
                      kTokenizer.Consume(strlen(pcParam));
                      spParam = new NiParameterInfo();
                      state = GET_PARAM_KEY;
                   }
                   else
                   {
                      state = SEARCH_FOR_CLOSE_PLUGIN;
                   }        
               }
               break;
           case GET_PARAM_KEY:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   if (kTokenizer.Consume("(") != 1 || kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin parameter name!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1);   
                   }

                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find Plugin parameter name!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   spParam->SetKey(strTemp);
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(",") != 1)
                   {
                      strErrors.Concatenate("Could not find ',' after Plugin parameter name!\n");
                      state = PARSE_ERROR;
                      break;
                   }
                   kTokenizer.Consume("\t \n\x00D");
                   state = GET_PARAM_VALUE;
               }
               break;
           case GET_PARAM_VALUE:
               {
                   // Eat all whitespaces
                   kTokenizer.Consume("\t \n\x00D");
                   const char* pcBuffer = kTokenizer.Peek();
                   if (pcBuffer[0] == '\"' && pcBuffer[1] == '\"')
                   {
                       strTemp = "\0";
                       kTokenizer.Consume(2);
                   }
                   else
                   {
                       strTemp = kTokenizer.GetNextToken("\"");
                       kTokenizer.Consume(1);                   
                   }
                   
                   if(kTokenizer.IsEmpty())
                   {
                      strErrors.Concatenate("Could not find param value!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   spParam->SetValue(strTemp);
                   kTokenizer.Consume("\t \n\x00D");
                   if(kTokenizer.Consume(")") != 1)
                   {
                      strErrors.Concatenate("Could not find ')' after param value!\n");
                      state = PARSE_ERROR;
                      break;
                   }

                   if (NiIsKindOf(NiViewerPluginInfo, spPlugin) && spParam->GetKey() ==
                       VIEWER_PLUGIN_TYPE)
                       spPlugin->SetValue(spParam->GetKey(), spParam->GetValue());
                   else
                       spPlugin->AddParameter(spParam);

                   kTokenizer.Consume("\t \n;\x00D");
                   state = SEARCH_FOR_PARAM;
               }
               break;
           case PARSE_ERROR:
               delete pkScript;
               return NULL;
               break;
       }
    }

    if (kTokenizer.IsEmpty() && state != SCRIPT_COMPLETED)
    {
        strErrors.Concatenate("String ran out before script was completed!\n");
        return NULL;
    }

    pkScript->MarkAsDirty(false);
    return pkScript;
}

//---------------------------------------------------------------------------
NiString NiDefaultScriptReader::GetFileExtensions()
{
    return "*.script";
}

//---------------------------------------------------------------------------
/// Creates an NiPluginInfo of the appropriate class based on the input
/// parameters
NiPluginInfo* NiDefaultScriptReader::CreateByType(NiString strClassName,
    NiString strName, NiString strVersion, NiString strType)
{
    NiPluginInfo* pkPluginInfo = NULL;
    if (strType.EqualsNoCase("PROCESS"))
        pkPluginInfo = new NiPluginInfo();
    else if (strType.EqualsNoCase("EXPORT"))
        pkPluginInfo = new NiExportPluginInfo();
    else if (strType.EqualsNoCase("IMPORT"))
        pkPluginInfo = new NiImportPluginInfo();
    else if (strType.EqualsNoCase("VIEWER"))
        pkPluginInfo = new NiViewerPluginInfo();

    if (!pkPluginInfo)
    {
        assert(!pkPluginInfo);
        strType = "PROCESS";
        pkPluginInfo = new NiPluginInfo();
    }

    pkPluginInfo->SetClassName(strClassName);
    pkPluginInfo->SetName(strName);
    pkPluginInfo->SetVersion(strVersion);
    pkPluginInfo->SetType(strType);
    return pkPluginInfo;
}