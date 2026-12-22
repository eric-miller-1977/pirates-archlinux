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

using System;
using Microsoft.Win32;

namespace AnimationToolUI
{
	/// <summary>
	/// Summary description for AssociateFileTypes.
	/// </summary>
	public class AssociateFileTypes
	{
        public static bool Associate(string strExtension, string strApplication, 
            string strIdentifier, string strDescription, string strIcon)
        {
            try 
            {
                RegistryKey ExtKey = null;
                ExtKey = GetKey(Registry.ClassesRoot, strExtension);
                if (ExtKey == null)
                    return false;
                ExtKey.SetValue("", strIdentifier);

                RegistryKey IdKey = null;
                IdKey = GetKey(Registry.ClassesRoot, strIdentifier);
                if (IdKey == null)
                    return false;

                IdKey.SetValue("", strDescription);

                RegistryKey IconKey = GetKey(IdKey, "DefaultIcon");
                if (IconKey == null)
                    return false;
                IconKey.SetValue("", strIcon);

                RegistryKey ShellKey = GetKey(IdKey, "shell");
                if (ShellKey == null)
                    return false;

                RegistryKey OpenKey = GetKey(ShellKey, "open");
                if (OpenKey == null)
                    return false;

                RegistryKey OpenCommandKey = GetKey(OpenKey, "command");
                if (OpenCommandKey == null)
                    return false;

                string CommandString = strApplication + " \"%1\"";
                OpenCommandKey.SetValue("", CommandString);

                ExtKey.Close();
                IdKey.Close();
                IconKey.Close();
                ShellKey.Close();
                OpenKey.Close();
                OpenCommandKey.Close();
                return true;
            }
            catch (Exception)
            {
                return false;
            }
        }

        private static RegistryKey GetKey(RegistryKey Parent, string SubKey)
        {
            string [] strSubKeys = Parent.GetSubKeyNames();
            foreach (string key in strSubKeys)
            {
                if (key.Equals(SubKey))
                {
                    return Parent.OpenSubKey(SubKey, true);
                }
            }

            return CreateKey(Parent, SubKey);
        }

        private static RegistryKey CreateKey(RegistryKey Parent, string SubKey)
        {
            return Parent.CreateSubKey(SubKey);
        }
	}
}
