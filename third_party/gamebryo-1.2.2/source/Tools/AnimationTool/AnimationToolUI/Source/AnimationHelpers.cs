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
using System.Drawing;
using System.Collections;
using System.ComponentModel;
using System.Windows.Forms;
using System.Data;
using System.IO;
using System.Runtime.InteropServices;
using System.Reflection;
using System.Diagnostics;
using NiManagedToolInterface;

namespace AnimationToolUI
{
	/// <summary>
	/// Summary description for AnimationHelpers.
	/// </summary>
    public class AnimationHelpers
    {
        #region KFM Helpers
        static public void OpenKFMFile(string strFilename)

        {
            // Ensure that the file path is a long path instead of a short
            // 8.3 path.
            string strLongPath = strFilename;
            strFilename = AppUtils.ToLongPathName(strFilename);

            if (strFilename == "")
            {
                string [] strVariables = new string[2];
                strVariables[0] = MessageBoxManager.ConvertFilename(
                    strLongPath);
                strVariables[1] =  "Could not locate File.";

                MessageBoxManager.DoMessageBox("LoadKFMError.rtf",
                    "Error Loading KFM File", MessageBoxButtons.OK,
                    MessageBoxIcon.Error, strVariables);

                MRUManager.RemoveFile(strLongPath);
                return;
            }

            if (MFramework.Instance.Animation.CanSave && 
                (MFramework.Instance.Animation.NeedToSave ||
                ProjectData.Instance.NeedToSave))
            {
                
                string[] strVariables = new string[1];
                bool bSaveAs = false;
                if (MFramework.Instance.Animation.KFMFilename == null)
                {
                    strVariables[0] = "Untitled";
                    bSaveAs = true;
                }
                else
                {
                    strVariables[0] = MessageBoxManager.ConvertFilename(
                        AppUtils.ExtractFileFromPath(MFramework.Instance
                        .Animation.KFMFilename));
                }

                DialogResult kRes = MessageBoxManager.DoMessageBox(
                    "FileHasChanged.rtf", "Save Changed File",
                    MessageBoxButtons.YesNo, MessageBoxIcon.Question,
                    strVariables);

                if (kRes == DialogResult.Yes)
                {
                    SaveKFMDlg(null, bSaveAs); 
                }
            }

            MFramework.Instance.Animation.NewKFM();

            if (!MFramework.Instance.Animation.LoadKFM(strFilename))
            {               
                string [] strVariables = new string[2];
                strVariables[0] = MessageBoxManager.ConvertFilename(
                    strFilename);
                strVariables[1] = MessageBoxManager.ConvertFilename(
                    MFramework.Instance.Animation.GetLastErrorString());

                MessageBoxManager.DoMessageBox("LoadKFMError.rtf",
                    "Error Loading KFM File", MessageBoxButtons.OK,
                    MessageBoxIcon.Error, strVariables);

                MRUManager.RemoveFile(strLongPath);

                return;
            }

            string strOriginalName = strFilename;

            int iDotIdx = strFilename.LastIndexOf('.');
            if (iDotIdx != -1)
            {
                strFilename = strFilename.Substring(0, iDotIdx);
                string strSettingsFilename = strFilename + ".settings";
                if (!ProjectData.Load(strSettingsFilename))
                {
                    string strLogMsg = "WARNING: Unable to load file: \"" + 
                        strSettingsFilename + "\"";
                    MLogger.LogWarning(strLogMsg);
                
                    // Try loading the old AnimationTool v1.0 files
                    string strSetFilename = strFilename + ".set";
                    string strMapFilename = strFilename + ".map";
                    if (!ProjectData.LoadOldSetFile(strSetFilename,
                        strMapFilename))
                    {
                        strLogMsg = "WARNING: Unable to load legacy " +
                            "AnimationTool files: \"" + strSetFilename +
                            "\" and \"" + strMapFilename + "\"";
                        MLogger.LogWarning(strLogMsg);
                    }
                }
            }

            MFramework.Instance.Input.SubmitCommand(
                MUICommand.CommandType.RESET_BACKGROUND_HEIGHT);
            MFramework.Instance.Input.SubmitCommand(
                MUICommand.CommandType.ZOOM_EXTENTS);

            if (MFramework.Instance.Animation.UnresolvedSequenceInfo.Count != 0)
            {
                Hashtable hashFilenames = new Hashtable();
                ArrayList aMissingFilenames = new ArrayList();
                ArrayList aMissingSequenceNames = new ArrayList();
                foreach (MSequence.MInvalidSequenceInfo kInfo in
                    MFramework.Instance.Animation.UnresolvedSequenceInfo)
                {
                    if (!hashFilenames.Contains(kInfo.Filename))
                    {
                        string strConvertedFilename = MessageBoxManager
                            .ConvertFilename(kInfo.Filename);
                        aMissingFilenames.Add(strConvertedFilename);
                        hashFilenames.Add(kInfo.Filename, null);
                    }
                    aMissingSequenceNames.Add(kInfo.Name);
                }

                string[] astrVariables = new string[2];
                astrVariables[0] = MessageBoxManager.CreateNonBulletedList(
                    aMissingFilenames);
                astrVariables[1] = MessageBoxManager.CreateNonBulletedList(
                    aMissingSequenceNames);
                MessageBoxManager.DoMessageBox("CannotFindKFError.rtf",
                    "Cannot Find Project KF Files", MessageBoxButtons.OK,
                    MessageBoxIcon.Error, astrVariables);
            }

            string strErrors = "";
            ArrayList kSequences = MFramework.Instance.Animation.Sequences;
            for (int i = 0; i < kSequences.Count; i++)
            {
                if (kSequences[i] == null)
                    continue;
                MSequence kSeq = (MSequence) kSequences[i];
                CheckForModelRootConflicts(kSeq, ref strErrors);
            }

            CorrectMissingTextAndMorphTags(ref strErrors);

            if (strErrors.Length != 0)
            {
                DoKFLoadError("(Multiple Files)",  
                    "\\pard\\par\n" + strErrors,
                    "Error(s) Loading Multiple KF Files");
            }

            try
            {
                // add successfully opened file to MRU list
                MRUManager.AddFile(strOriginalName);
            }
            catch (Exception ex)
            {
                MLogger.LogWarning(ex.Message);
                // remove file from MRU list
                MRUManager.RemoveFile(strOriginalName);
            }
            
   
            //TestFrequencies();
            //TestPhases();           
        }
    
    
        static public void OpenKFMDlg(System.Windows.Forms.Form kForm)
        {
            OpenFileDialog dlg = new OpenFileDialog();
            dlg.Filter = "Animation Tool Files (*.kfm)|*.kfm";
            if (dlg.ShowDialog(kForm) == DialogResult.OK)
            {
                string strFilename = dlg.FileName;                

                string strLog = UserLogs.GetLogString(UserLogs.LogType.KFM_DLG_OK);
                MLogger.LogGeneral(strLog + strFilename);

                AnimationHelpers.OpenKFMFile(strFilename);
            }
            else
            {
                string strLog = UserLogs.GetLogString(UserLogs.LogType.KFM_DLG_CANCEL);
                MLogger.LogGeneral(strLog);
            }
        }

        static public void SaveKFMDlg(System.Windows.Forms.Form kForm,
            bool bSaveAs)
        {
            if (!MFramework.Instance.Animation.CanSave)
            {
                MessageBoxManager.DoErrorBox(
                    "CannotSaveIncompleteProject.rtf",
                    "Cannot Save Incomplete Project", null);
                return;
            }

            string strFilename = MFramework.Instance.Animation.KFMFilename;

            if (strFilename == null || strFilename.Length == 0)
                bSaveAs = true;

            if (bSaveAs)
            {
                SaveFileDialog dlg = new SaveFileDialog();
                if (strFilename != null && strFilename.Length != 0)
                    dlg.FileName = strFilename;
                dlg.Filter = "Animation Tool Files (*.kfm)|*.kfm";
                bool bSave = dlg.ShowDialog(kForm) == DialogResult.OK;
                if (bSave)
                {
                    strFilename = dlg.FileName;
                    string strLog = UserLogs.GetLogString(UserLogs.LogType.KFM_DLG_OK);
                    MLogger.LogGeneral(strLog + strFilename);
                }
                else
                {
                    string strLog = UserLogs.GetLogString(UserLogs.LogType.KFM_DLG_CANCEL);
                    MLogger.LogGeneral(strLog);
                    return;
                }
            }

            string strSettingsFilename = null;
            string strHeaderFilename = null;
            bool bSettingsReadOnly = false;
            bool bHeaderReadOnly = false;
            bool bKFMReadOnly = false;

            int iDotIdx = strFilename.LastIndexOf('.');
            
            if (iDotIdx != -1)
            {
                string strFilenameBase = strFilename.Substring(0, iDotIdx);
                strSettingsFilename = strFilenameBase + ".settings";
                strHeaderFilename = strFilenameBase + "_Anim.h";

                if (File.Exists(strSettingsFilename) && 
                    (File.GetAttributes(strSettingsFilename) & FileAttributes.ReadOnly) ==
                    FileAttributes.ReadOnly)
                {
                    bSettingsReadOnly = true;
                }

                if (File.Exists(strHeaderFilename) && 
                    (File.GetAttributes(strHeaderFilename) & FileAttributes.ReadOnly) ==
                    FileAttributes.ReadOnly)
                {
                    bHeaderReadOnly = true;
                }
            }

            if (File.Exists(strFilename) && 
                (File.GetAttributes(strFilename) & FileAttributes.ReadOnly) ==
                FileAttributes.ReadOnly)
            {
                bKFMReadOnly = true;
            }
            
            if (bKFMReadOnly || bSettingsReadOnly || bHeaderReadOnly)
            {
                string strFile = null;
                ArrayList kFileArray = new ArrayList();
                if (bKFMReadOnly)
                    kFileArray.Add(AppUtils.ExtractFileFromPath(strFilename));
                if (bSettingsReadOnly)
                    kFileArray.Add(AppUtils.ExtractFileFromPath(strSettingsFilename));
                if (bHeaderReadOnly)
                    kFileArray.Add(AppUtils.ExtractFileFromPath(strHeaderFilename));

                strFile = MessageBoxManager.CreateBulletedList(kFileArray);
                string strAppTitle = "Animation Tool";

                FileOverwriteForm kOverwriteForm = new FileOverwriteForm(
                    strFile, strAppTitle);
                DialogResult kRes = kOverwriteForm.ShowDialog(kForm);
                if (kRes == DialogResult.Yes)
                {
                    // Save As
                    SaveKFMDlg(kForm, true); 
                    return;
                }
                else if (kRes == DialogResult.No)
                {
                    // Overwrite
                    try 
                    {
                        if (bKFMReadOnly)
                            File.SetAttributes(strFilename, FileAttributes.Normal);
                        if (bSettingsReadOnly)
                            File.SetAttributes(strSettingsFilename, FileAttributes.Normal);
                        if (bHeaderReadOnly)
                            File.SetAttributes(strHeaderFilename,FileAttributes.Normal);
                        
                    }
                    catch(Exception e)
                    {
                        Debug.Assert(false, e.Message);
                        return;
                    }
                }
                else
                {
                    // Cancel
                    return;
                }
            }

            if (File.Exists(strFilename) &&
                (File.GetAttributes(strFilename) & FileAttributes.ReadOnly) ==
                    System.IO.FileAttributes.ReadOnly)
            {
                Debug.Assert(false, "File.SetAttributes failed!");
                ShowSaveError(strFilename, "File is read-only.");
                return;
            }

            if (File.Exists(strSettingsFilename) &&
                (File.GetAttributes(strSettingsFilename) & FileAttributes.ReadOnly) ==
                System.IO.FileAttributes.ReadOnly)
            {
                Debug.Assert(false, "File.SetAttributes failed!");
                ShowSaveError(strSettingsFilename, "File is read-only.");
                return;
            }

            if (File.Exists(strHeaderFilename) &&
                (File.GetAttributes(strHeaderFilename) & FileAttributes.ReadOnly) ==
                System.IO.FileAttributes.ReadOnly)
            {
                Debug.Assert(false, "File.SetAttributes failed!");
                ShowSaveError(strHeaderFilename, "File is read-only.");
                return;
            }

            if (!MFramework.Instance.Animation.SaveKFM(strFilename))
            {
                ShowSaveError(strFilename, 
                    MFramework.Instance.Animation.GetLastErrorString());
                return;
            }

            if (strSettingsFilename != null)
            {
                bool bWriteSettings = ProjectData.Save(strSettingsFilename);
                Debug.Assert(bWriteSettings, "Failed to write settings", "Failed to write settings");
            }

            if (strHeaderFilename != null)
            {
                bool bWriteHeader = ProjectData.Instance.WriteHeaderFile(strHeaderFilename);
                Debug.Assert(bWriteHeader, "Failed to write header", "Failed to write header");
            }
            
            try
            {
                // add successfully opened file to MRU list
                MRUManager.AddFile(strFilename);
            }
            catch (Exception ex)
            {
                MLogger.LogWarning(ex.Message);
                // remove file from MRU list
                MRUManager.RemoveFile(strFilename);
            }                 
        }

        private static void ShowSaveError(string strFilename, string strError)
        {
            string [] strVariables = new string[2];
            strVariables[0] = MessageBoxManager.ConvertFilename(strFilename);
            strVariables[1] = strError + "\\par\n";
                    
            MessageBoxManager.DoMessageBox(
                "SaveKFMError.rtf", 
                "Error Saving KFM",
                MessageBoxButtons.OK,
                MessageBoxIcon.Error, strVariables);
        }

        #endregion

        #region KF Helpers

        private static void LoadKF(string strFilename,
             ref string strErrors)
        {
                
            MAnimation kAnim = MFramework.Instance.Animation;
            ArrayList kSequenceNames = kAnim.GetSequencesNamesFromFile(
                strFilename);

            if (kSequenceNames == null)
            {
                strErrors += kAnim.GetLastErrorString();
            }
            else
            {
                ArrayList kAlreadyLoaded = new ArrayList(); 
                int i = 0;
                foreach (string strName in kSequenceNames)
                {
                    if (SequenceAlreadyExists(strName, 
                        strFilename, i))
                    {
                        kAlreadyLoaded.Add(strName);
                        i++;
                        continue;
                    }

                    MSequence kSeq = kAnim.AddSequence(
                        kAnim.FindUnusedSequenceID(), strName,  strFilename,
                        i);

                    if (kSeq == null)
                    {
                        strErrors += kAnim.GetLastErrorString() + "\\par\n";
                    }
                    else
                    {
                        CheckForModelRootConflicts(kSeq, ref strErrors);
                    }
                    i++;
                }

                if (kAlreadyLoaded.Count != 0)
                {
                    string [] strAlreadyLoaded = new 
                        string[kAlreadyLoaded.Count];
                    int j = 0;
                    foreach (string str in kAlreadyLoaded)
                    {
                        strAlreadyLoaded[j]=str;
                        j++;
                    }
                    string strList = MessageBoxManager.CreateBulletedList(
                        strAlreadyLoaded);
                    strErrors += "The following sequences were already " +
                        "loaded:\\par" + strList;
                }
            }

                
        }

        private static bool VerifyValidFile()
        {
            if (!MFramework.Instance.Animation.CanSave)
            {
                MessageBoxManager.DoErrorBox(
                    "CannotCompleteOperationDueToIncompleteProj.rtf",
                    "Cannot Complete Operation", null);
                return false;
            }
            return true;
        }

        private static bool SequenceAlreadyExists(string strName, 
            string strFilename, int iIndex)
        {
            foreach (MSequence kSeq in
                MFramework.Instance.Animation.Sequences)
            {
                if (kSeq != null && 
                    AppUtils.EqualsNoCase(AppUtils.ExtractFileFromPath(
                    kSeq.Filename), AppUtils.ExtractFileFromPath(strFilename))
                    && kSeq.AnimIndex == iIndex)
                {
                    return true;
                }
            }
            return false;
        }

        private static void DoKFLoadError(string strFilename,
             string strError, string strTitle)
        {
            string [] strVariables = new string[2];
            strVariables[0] = MessageBoxManager.ConvertFilename(strFilename);
            strVariables[1] = strError + "\\par\n";
                    
            MessageBoxManager.DoMessageBox(
                "LoadKFError.rtf", 
                strTitle,
                MessageBoxButtons.OK,
                MessageBoxIcon.Error, strVariables);
        }

        public static void OpenMultipleKFFiles(
            string [] strKFFilenames)
        {
            MAnimation kAnim = MFramework.Instance.Animation;
            string strErrors = "";

            foreach (string Filename in strKFFilenames)
            {
                string strCurrentErrors = "";
                LoadKF(Filename, ref strCurrentErrors);

                if (strCurrentErrors.Length != 0)
                {
                    strErrors += "Filename: " +
                        MessageBoxManager.ConvertFilename(Filename) +
                        "\\par\n\\par\nErrors:\\par\n" + strCurrentErrors
                        + "\\par\n\\par\n";
                }
            }

            if (strErrors.Length != 0)
            {
                DoKFLoadError("(Multiple Files)",  
                    "\\pard\\par\n" + strErrors,
                    "Error Loading Multiple KF Files");
            }
        }

        public static void OpenMultipleKFsDialog(
            System.Windows.Forms.Form kForm)
        {
            if (!VerifyValidFile())
                return;

            OpenFileDialog OpenDialog_KF = new OpenFileDialog();
            OpenDialog_KF.DefaultExt = "kf";
            OpenDialog_KF.Filter = "KF files (*.kf)|*.kf";
            OpenDialog_KF.Title = "Open KF File(s)";
            OpenDialog_KF.Multiselect = true;

            if(OpenDialog_KF.ShowDialog(kForm) == DialogResult.OK)
            {
                foreach (string str in OpenDialog_KF.FileNames)
                {
                    MLogger.LogGeneral("   " + str);                   
                }

                OpenMultipleKFFiles(OpenDialog_KF.FileNames);
            }
            else
            {
                MLogger.LogGeneral("   Cancel");                   
            }
        }

        public static bool DoMissingKFDialog(
            System.Windows.Forms.Form kForm, bool bUseFilenamePath, 
            ref string strFilename, ref bool bCancel)
        {
            OpenFileDialog OpenDialog_KF = new OpenFileDialog();
            if (bUseFilenamePath)
                OpenDialog_KF.FileName = strFilename;
            else
                OpenDialog_KF.FileName = Path.GetFileName(strFilename);

            OpenDialog_KF.DefaultExt = "kf";
            OpenDialog_KF.Filter = "KF files (*.kf)|*.kf";
            OpenDialog_KF.Title = "Find Missing KF File";
            OpenDialog_KF.Multiselect = false;
            OpenDialog_KF.CheckFileExists = true;
            OpenDialog_KF.CheckPathExists = true;

            DialogResult dr = OpenDialog_KF.ShowDialog(kForm);

            if (dr == DialogResult.OK)
            {
                strFilename = OpenDialog_KF.FileName;
                return true;
            }
            else if (dr == DialogResult.Cancel)
            {
                bCancel = true;
            }
            return false;
        }

        private static bool CheckForModelRootConflicts(MSequence kSeq,
            ref string strErrors)
        {
            ArrayList kConflicts = MFramework.Instance.Animation
                .GetModelRootConflictsForSequence(kSeq);
            
            if (kConflicts.Count != 0)
            {
                strErrors += "The following objects were not found when " +
                    "attempting to attach \"" + kSeq.Name + "\" to the " +
                    "current scene:\\par";
                strErrors += MessageBoxManager.CreateBulletedList(kConflicts)
                    + "\\par\n\\par\n";;
                return true;
            }

            return false;
        }
        #endregion

        #region Transition Helpers
        public static bool ConvertTransition(ref ArrayList Transitions, 
            MTransition.TransitionType eConvertToType,
            ArrayList ChainSequences)
        {
            bool bChanged = false;
            DialogResult kYesNoCancelResult = DialogResult.None;

            for (int i = 0; i < Transitions.Count; i++)
            {
                MTransitionData data = ((MTransitionData)Transitions[i]);
                MTransition Tran = data.Transition;
                MSequence Src = data.Source;
                MSequence Dest = data.Destination;
                if (data.Source == data.Destination)
                    continue;

                string strOldTran = "";
                string strNewTran = "";
                if (Tran == null && eConvertToType 
                    != MTransition.TransitionType.Trans_None)
                {
                    if (eConvertToType ==
                        MTransition.TransitionType.Trans_Chain)
                    {
                        Tran = MFramework.Instance.Animation.AddTransition(
                            Src.SequenceID, Dest.SequenceID, 
                            MTransition.TransitionType.Trans_ImmediateBlend,
                            0.5f);
                        ConvertChainTransition(Tran, ChainSequences);
                    }
                    else
                    {
                        Tran = MFramework.Instance.Animation.AddTransition(
                            Src.SequenceID, Dest.SequenceID, eConvertToType,
                            0.5f);
                    }
                    
                    strOldTran = ProjectData.GetTypeNameForTransitionType(
                        MTransition.TransitionType.Trans_None);
                    strNewTran = ProjectData.GetTypeNameForTransitionType(
                        eConvertToType);
                    data.Transition = Tran;
                    bChanged = true;
                }
                else if (Tran != null)
                {
                    string[] strArray  = new string[2];
                    strArray[0] = ProjectData.GetTypeNameForTransitionType(
                        Tran.StoredType);
                    strArray[1] = ProjectData.GetTypeNameForTransitionType(
                        eConvertToType);
                    strOldTran = strArray[0];
                    strNewTran = strArray[1];
                
                    
                    if (kYesNoCancelResult == DialogResult.None)
                    {
                        kYesNoCancelResult = MessageBoxManager
                            .DoMessageBox("ChangeTransitionWarning.rtf", 
                            "Change Transition Warning",
                            MessageBoxButtons.YesNoCancel,
                            MessageBoxIcon.Question, strArray);
                    }

                    if (kYesNoCancelResult == DialogResult.Yes)
                    {
                        bool bUserAbortedDueToChainDependency = false;
                        ArrayList kList = GetChainDependencies(Tran);
                        if (kList.Count != 0)
                        {
                            string [] strTrans = new string[kList.Count];
                            int j = 0;
                            foreach (MTransition tran in kList)
                            {
                                strTrans[j] = "\"" + tran.Source + "\" to \"" + 
                                    tran.Destination + "\"";
                                j++;
                            }

                            string [] strVariables = new string[3];
                            strVariables[0] = Tran.Source.Name +
                                '"' + " to " + '"' + Tran.Destination.Name;
                            strVariables[1] = "transition";
                            strVariables[2] = MessageBoxManager.CreateBulletedList(strTrans);

                            string strEmbeddedMsg;
                            switch(eConvertToType)
                            {
                                case MTransition.TransitionType.Trans_None:
                                    strEmbeddedMsg = "DependentChainsFoundDeleteDelete.rtf";
                                    break;
                                case MTransition.TransitionType.Trans_Chain:
                                    strEmbeddedMsg = "DependentChainsFoundModifyDelete.rtf";
                                    break;
                                default:
                                    strEmbeddedMsg = "DependentChainsFoundModifyModify.rtf";
                                    break;
                            }

                            if (MessageBoxManager.DoMessageBox(strEmbeddedMsg,
                                "Chain Transition Dependencies Found", 
                                MessageBoxButtons.YesNo, MessageBoxIcon.Warning, 
                                strVariables) != DialogResult.Yes)
                            {
                                bUserAbortedDueToChainDependency = true;
                            }
                        }

                        if (bUserAbortedDueToChainDependency == false)
                        {
                            if (eConvertToType == MTransition.TransitionType
                                .Trans_None)
                            {
                                MFramework.Instance.Animation.RemoveTransition(
                                    Src.SequenceID, Dest.SequenceID);
                                Tran = null;
                            }
                            else if (eConvertToType ==
                                MTransition.TransitionType.Trans_Chain)
                            {
                                ConvertChainTransition(Tran, ChainSequences);
                            }
                            else
                            {
                                Tran.StoredType = eConvertToType;
                            }

                            data.Transition = Tran;
                            bChanged = true;

                        }
                    }
                }

                if (bChanged)
                {
                    MLogger.LogGeneral("Changed transition (\"" + Src + "\" to \"" + Dest + 
                        "\") from \"" + strOldTran + "\" to \"" + 
                        strNewTran + "\"");
                }
            }

            return bChanged;
        }

        public static void ConvertChainTransition(MTransition tran,
            ArrayList aChainSequences)
        {
            Debug.Assert(aChainSequences != null);

            if (tran.Type != MTransition.TransitionType.Trans_Chain)
            {
                float[] afDurations = new float[aChainSequences.Count - 2];
                MSequence[] aSequences = new MSequence[aChainSequences.Count -
                    2];

                for (int j = 1; j < aChainSequences.Count - 1; j++)
                {
                    afDurations[j - 1] =
                        MTransition.MChainInfo.MAX_DURATION;
                    aSequences[j - 1] = (MSequence) aChainSequences[j];
                }

                tran.ConvertToChain(aSequences, afDurations);
                return;
            }

            ReplaceChainTransition(tran, aChainSequences);
        }

        public static void ReplaceChainTransition(MTransition tran,
            ArrayList aChainSequences)
        {
            Debug.Assert(aChainSequences != null);

            float[] afDurations = new float[aChainSequences.Count - 2];
            MSequence[] aSequences = new MSequence[aChainSequences.Count -
                2];

            for (int j = 0; j < afDurations.Length; j++)
                afDurations[j] = MTransition.MChainInfo.MAX_DURATION;

            // Save Duration settings...
            int i;
            for (i = 1; i < aChainSequences.Count - 1; i++)
            {
                MSequence seq = (MSequence) aChainSequences[i];

                int iOccurance = 0;
                for (int iPrev = i-1; iPrev >=0; iPrev--)
                {
                    if (seq.SequenceID == ((MSequence)aChainSequences[iPrev]).SequenceID)
                        iOccurance++;
                }

                int iFoundIdx = tran.GetChainInfoIndex(seq.SequenceID, iOccurance);
                
                if (iFoundIdx != -1)
                {
                    afDurations[i-1] = tran.ChainInfo[iFoundIdx].Duration;
                }
            }

            i=0;
            for (int iInsertIdx = 1; iInsertIdx < aChainSequences.Count-1; iInsertIdx++)
            {
                MSequence seq = (MSequence) aChainSequences[iInsertIdx];
                aSequences[i] = seq;
                i++;
            }

            tran.ReplaceChain(aSequences, afDurations);
        }

//        public static void TestPhases()
//        {
//            // TestFunction
//            foreach (MSequence seq in MFramework.Instance.Animation
//                .Sequences)
//            {
//                    seq.Phase = seq.Length / 2.0f;
//            }
//        }
//
//        public static void TestFrequencies()
//        {
//            float fFreq = 0.3f;
//
//            // TestFunction
//            foreach (MSequence seq in MFramework.Instance.Animation
//                .Sequences)
//            {               
//                seq.Frequency = fFreq;
//                fFreq += 1.0f;
//
//                if (fFreq > 6.0f)
//                    fFreq = 0.3f;
//
//
//                // Ensure that our defaults are initialize correctly  
//                if (seq.Transitions != null)
//                {
//                    foreach (MTransition t in seq.Transitions)
//                    {
//                        t.DefaultTransitionTime = seq.Length;
//                    }
//                }
//            }
//        }

        public static ArrayList GetSequenceGroupDependencies(MSequence seq)
        {
            ArrayList aDependents = new ArrayList();

            foreach (MSequenceGroup sgPossibleDep in 
                MFramework.Instance.Animation.SequenceGroups)
            {
                MSequenceGroup.MSequenceInfo[] aSeqInfo = sgPossibleDep.SequenceInfo;

                if (aSeqInfo == null)
                    continue;

                foreach (MSequenceGroup.MSequenceInfo seqInfo in aSeqInfo)
                {
                    if (seqInfo == null)
                        continue;

                    if (seq.SequenceID == seqInfo.SequenceID)
                    {
                        // A possible dependency... we can break;
                        aDependents.Add(sgPossibleDep);
                        break;
                    }                   
                }
            }

            return aDependents;
        }

        public static ArrayList GetChainDependencies(MTransition tran)
        {
            MSequence srcSeq = tran.Source;
            MSequence destSeq = tran.Destination;

            ArrayList aDependents = new ArrayList();
            foreach (MSequence seqPossibleDep in
                MFramework.Instance.Animation.Sequences)
            {
                if (seqPossibleDep == null || seqPossibleDep.Transitions == null)
                    continue;

                foreach (MTransition kT in seqPossibleDep.Transitions)
                {
                    if (kT == null)
                        continue;

                    if (kT == tran)
                        continue;

                    if (kT.Type != MTransition.TransitionType.Trans_Chain)
                        continue;

                    MTransition.MChainInfo[] akInfo = kT.ChainInfo;

                    // First check source to initial chain...
                    // and second to last to final...
                    if (kT.SrcID == srcSeq.SequenceID)
                    {
                        if (akInfo[0].SequenceID == destSeq.SequenceID)
                        {
                            aDependents.Add(kT);
                            continue;
                        }
                    }

                    if (akInfo[akInfo.Length-1].SequenceID == srcSeq.SequenceID)
                    {
                        if (kT.DesID == destSeq.SequenceID)
                        {
                            aDependents.Add(kT);
                            continue;
                        }
                    }

                    // interior sections....
                    for (int i=1; i<akInfo.Length-1; i++)
                    {
                        MTransition.MChainInfo info = akInfo[i];

                        // If we find the same pair, report this chain
                        if (info.SequenceID == srcSeq.SequenceID)
                        {                        
                            if (akInfo[i+1].SequenceID == destSeq.SequenceID)
                            {
                                aDependents.Add(kT);
                                break;
                            }
                        }
                    }

                }
            }

            return aDependents;
        }

        public static ArrayList GetChainDependencies(MSequence seq)
        {
            ArrayList aDependents = new ArrayList();
            foreach (MSequence seqPossibleDep in
                MFramework.Instance.Animation.Sequences)
            {
                if (seq.SequenceID == seqPossibleDep.SequenceID)
                    continue;
                
                if (seqPossibleDep.Transitions != null)
                {
                    foreach (MTransition tran in seqPossibleDep.Transitions)
                    {
                        if (tran.Type ==
                            MTransition.TransitionType.Trans_Chain)
                        {
                            foreach (MTransition.MChainInfo info in
                                tran.ChainInfo)
                            {
                                if (info.SequenceID == seq.SequenceID)
                                {
                                    aDependents.Add(tran);
                                    break;
                                }
                            }
                        }
                    }
                }
            }

            return aDependents;
        }

        static public MTransition.TransitionType GetCommonStoredType(
            ArrayList kList)
        {
            MTransition.TransitionType eType = MTransition.TransitionType
                .Trans_None;

            MTransition kTran = ((MTransitionData)kList[0]).Transition;
            if (kTran != null)
                eType = kTran.StoredType;

            for (int i = 1; i < kList.Count; i++)
            {
                MTransitionData data = (MTransitionData) kList[i];

                if (data.Source == data.Destination)
                    continue;

                if (data.Transition != null && 
                    data.Transition.StoredType != eType)
                {
                    return MTransition.TransitionType.Trans_MultipleSelected;
                }
                else if (data.Transition != null && 
                    data.Transition.StoredType ==
                    MTransition.TransitionType.Trans_Chain)
                {
                    return MTransition.TransitionType.Trans_MultipleSelected;
                }
                else if (data.Transition == null && eType != 
                    MTransition.TransitionType.Trans_None)
                {
                    return MTransition.TransitionType.Trans_MultipleSelected;
                }
            }

            return eType;
        }

        static public ArrayList GetPossibleTransitionTypes(
            ArrayList TransitionData)
        {
            ArrayList PossibleTransitionList = null;
            foreach (MTransitionData data in TransitionData)
            {
                ArrayList kValidTypes =
                    MTransition.GetValidTypesForTransition(data.Source,
                    data.Destination);
                if (data.Source == data.Destination)
                    continue;

                if (PossibleTransitionList == null)
                {
                    PossibleTransitionList = kValidTypes;
                }
                else
                {
                    ArrayList kNewList = new ArrayList(0);
                    foreach (MTransition.TransitionType type in
                        PossibleTransitionList)
                    {
                        if (type == MTransition.TransitionType.Trans_Chain)
                            continue;
                        else if (kValidTypes.Contains(type))
                            kNewList.Add(type);
                    }
                    PossibleTransitionList = kNewList;
                }
            }
            return PossibleTransitionList;
        }

        public static bool DoTransitionsExist()
        {
            foreach (MSequence seq in 
                MFramework.Instance.Animation.Sequences)
            {
                MTransition[] at = seq.Transitions;

                if (at == null)
                    continue;

                if (at.Length > 0)
                    return true;
            }

            return false;
        }

        #endregion

        #region Sequence Helpers
        
        public static bool DoSequencesExist()
        {
            ArrayList alSeq = MFramework.Instance.Animation.Sequences;

            if (alSeq == null || alSeq.Count < 1)
                return false;

            return true;
        }


        public static void CorrectMissingTextAndMorphTags(ref string strErrors)
        {
            MSharedData.Instance.Lock();
            ArrayList kTransitionsToRemove = new ArrayList();
            MAnimation kAnim = MFramework.Instance.Animation;

            // Remove all invalid Morphs, Delayed Blends, and Immediate
            // Blends due to missing text keys
            if (kAnim.Sequences != null)
            {
                foreach (MSequence kSequence in kAnim.Sequences)
                {
                    if (kSequence.Transitions == null)
                        continue;

                    foreach (MTransition kTrans in kSequence.Transitions)
                    {
                        if (kTrans.Type == MTransition.TransitionType.Trans_DelayedBlend)
                        {
                            // Go through all blend pairs
                            // If one uses a text key that does not exist,
                            // add the transition to the removal list.
                            bool bRemove = false;
                            if (kTrans.BlendPairs == null)
                            {
                                kTransitionsToRemove.Add(kTrans);
                                continue;
                            }

                            foreach (MTransition.MBlendPair kPair in kTrans.BlendPairs)
                            {
                                if (!DoesTextKeyExist(kTrans.Source, kPair.StartKey) ||
                                    !DoesTextKeyExist(kTrans.Destination, kPair.TargetKey))
                                {
                                    bRemove = true;
                                    break;
                                }
                            }

                            if (bRemove)
                            {
                                kTransitionsToRemove.Add(kTrans);
                            }
                        }
                        else if (kTrans.Type == MTransition.TransitionType.Trans_Morph)
                        {
                            if (false == kTrans.Source.CanSyncTo(kTrans.Destination))
                            {
                                kTransitionsToRemove.Add(kTrans);
                            }
                        }
                        else if (kTrans.Type == MTransition.TransitionType.Trans_ImmediateBlend)
                        {
                            if (kTrans.ImmediateOffsetTextKey != null && 
                                !DoesTextKeyExist(kTrans.Destination, kTrans.ImmediateOffsetTextKey))
                            {
                                kTransitionsToRemove.Add(kTrans);
                            }
                        }
                    }
                }
            }

            if (kTransitionsToRemove.Count != 0)
            {
                ArrayList kDepChainsAsStrings = new ArrayList();
                // Find any dependent chains so that we can warn
                // the user that we will be deleting them as well
                foreach (MTransition kTrans in kTransitionsToRemove)
                {
                    ArrayList kDepChainsList = GetChainDependencies(kTrans);
                    if (kDepChainsList.Count != 0)
                    {
                        foreach (MTransition kDepChain in kDepChainsList)
                        {
                            kDepChainsAsStrings.Add("Chain \"" + kDepChain.Source + "\" to \"" + 
                                kDepChain.Destination + "\" is dependent on the transition \"" +
                                kTrans.Source + "\" to \"" + kTrans.Destination + "\"");
                        }
                    }
                }

                strErrors += "Required text or morph keys were not found for the " +
                    "following transitions:\\par(These transitions will be removed)\\par";

                ArrayList kTransitionsAsStrings = new ArrayList();
                foreach (MTransition kTrans in kTransitionsToRemove)
                {
                    kTransitionsAsStrings.Add( "\"" + kTrans.Source + "\" to \"" + 
                        kTrans.Destination + "\"");
                    kAnim.RemoveTransition(kTrans.SrcID, kTrans.DesID);
                }

                strErrors += MessageBoxManager.CreateBulletedList(kTransitionsAsStrings)
                    + "\\par\n\\par\n";    

                kTransitionsToRemove.Clear();

                if (kDepChainsAsStrings.Count != 0)
                {
                    strErrors += "The following chain transitions were dependent on deleted transitions:\\par(These chain transitions will be removed)\\par";
                    strErrors += MessageBoxManager.CreateBulletedList(kDepChainsAsStrings)
                        + "\\par\n\\par\n"; 
                }
            }


            // Find all SequenceGroups that have synchronized sequences
            // If they can no longer sync, reset their sync to none.
            
            ArrayList kResetSeqInGroup = new ArrayList();
            if (kAnim.SequenceGroups != null)
            {
                foreach (MSequenceGroup kGroup in kAnim.SequenceGroups)
                {
                    if (kGroup.SequenceInfo == null)
                        continue;

                    foreach (MSequenceGroup.MSequenceInfo kSeqInfo in kGroup.SequenceInfo)
                    {
                        if (kSeqInfo.Synchronized == true )
                        {
                            MSequence kSyncSeq = kAnim.GetSequence(kSeqInfo.SynchronizeToSequenceID);
                            if (kSyncSeq == null || !kSeqInfo.Sequence.CanSyncTo(kSyncSeq))
                            {                
                                kResetSeqInGroup.Add("Group: \"" + kGroup.Name + "\"  Sequence: \""
                                    + kSeqInfo.Sequence.Name + "\"");
                                kSeqInfo.ResetSyncSequence();
                            }
                        }
                    }
                }
            }


            if (kResetSeqInGroup.Count != 0)
            {
                strErrors += "Required text or morph keys were not found for the " +
                    "following synchronized sequences in sequence groups:\\par(These sequences will be no longer be synchronized)\\par";

                strErrors += MessageBoxManager.CreateBulletedList(kResetSeqInGroup)
                    + "\\par\n\\par\n";    

                kResetSeqInGroup.Clear();
            }

            MSharedData.Instance.Unlock();
        }

        private static bool DoesTextKeyExist(MSequence kSequence, string strKey)
        {
            Debug.Assert(strKey != null);
            foreach (MSequence.MTextKey kKey in kSequence.TextKeys)
            {
                if (kKey.Text == strKey)
                    return true;
            }

            return false;
        }

        #endregion

        #region Model Helpers

        public static bool OpenModelFile(string strFilename,
            System.Windows.Forms.Form kForm)
        {
            string strDefaultDir = AppUtils.ExtractDirFromPath(
                strFilename);
            if (MFramework.Instance.Animation.BaseKFMPath == String.Empty)
            {
                MFramework.Instance.Animation.BaseKFMPath = strDefaultDir;
            }

            if (!MFramework.Instance.Animation.SetModelPathAndRoot(
                strFilename, null))
            {
                string[] astrVariables = new string[]
                        {
                            MessageBoxManager.ConvertFilename(
                            strFilename),
                            MFramework.Instance.Animation.GetLastErrorString()
                        };
                MessageBoxManager.DoMessageBox("LoadKFError.rtf",
                    "NIF File Load Error", MessageBoxButtons.OK,
                    MessageBoxIcon.Error, astrVariables);
                return false;
            }

            return DoModelRootDialog(kForm);
        }

        public static bool OpenModelDialog(
            System.Windows.Forms.Form kForm, bool bLoadFileOnOK,
            ref string strFilename, ref bool bCancel)
        {
            System.Windows.Forms.OpenFileDialog ofdNIFFile =
                new System.Windows.Forms.OpenFileDialog();
            ofdNIFFile.DefaultExt = "NIF";
            ofdNIFFile.Filter = "Gamebryo NIF files|*.NIF";
            ofdNIFFile.Title = "Open Character NIF";
            ofdNIFFile.FileName = strFilename;
            
            DialogResult dr = ofdNIFFile.ShowDialog(kForm);
            if (dr == DialogResult.OK)
            {
                strFilename = ofdNIFFile.FileName;
                    
                if (bLoadFileOnOK)
                {
                    return OpenModelFile(ofdNIFFile.FileName, kForm);
                }
                else
                {
                    return true;
                }
            }
            else if (dr == DialogResult.Cancel)
            {
                bCancel = true;
                return false;
            }

            return false;
        }

        public static bool OpenModelDialog(
            System.Windows.Forms.Form kForm)
        {
            string strFilename = null;
            bool bCancel = false;
            return OpenModelDialog(kForm, true,
                ref strFilename, ref bCancel);
        }

        public static bool GetModelAndRootNames(
            System.Windows.Forms.Form kParentForm,
            ref string strModelPath, ref string strModelRoot,
            ref bool bCancel)
        {
            if (!OpenModelDialog(kParentForm, false, ref strModelPath, ref bCancel))
                return false;

            uint uiIndex = MSceneGraph.Instance.LoadAndAddNIF(strModelPath);
            if (uiIndex == MSceneGraph.INVALID_INDEX)
                return false;

            MSceneObject kScene = MSceneGraph.Instance.GetScene(uiIndex);
            bool bSuccess = DoModelRootDialog(kParentForm, kScene, strModelPath, ref strModelRoot,
                ref bCancel);

            MSceneGraph.Instance.RemoveScene(uiIndex);
            return bSuccess;
        }

        public static bool DoModelRootDialog(
            System.Windows.Forms.Form kParentForm,
            MSceneObject kScene, string strFullModelPath,
            ref string strModelRoot, ref bool bCancel)
        {
            CharacterEditForm kForm = new CharacterEditForm(strFullModelPath, 
                kScene, strModelRoot);
            DialogResult dr = kForm.ShowDialog(kParentForm);
            if (dr == DialogResult.OK)
            {
                strModelRoot = kForm.ModelRoot;
                return true;
            }
            else if (dr == DialogResult.Cancel)
            {
                bCancel = true;
                return false;
            }

            return false;
        }

        public static bool DoModelRootDialog(
            System.Windows.Forms.Form kParentForm)
        {
            string strFullPath = null;
            // Update model path text box contents.
            if (MFramework.Instance.Animation.FullModelPath == null ||
                MFramework.Instance.Animation.FullModelPath == string.Empty)
            {
                strFullPath = "<UNDEFINED>";
            }
            else
            {
                strFullPath = MFramework.Instance.Animation.FullModelPath;
            }

            MSceneObject kScene = MSceneGraph.Instance.GetScene(MSceneGraph.Instance.CharacterIndex);
            CharacterEditForm kForm = new CharacterEditForm(strFullPath, 
                kScene, MFramework.Instance.Animation.ModelRoot);
            DialogResult dr = kForm.ShowDialog(kParentForm);
            
            if (dr == DialogResult.OK)
            {
                if (MFramework.Instance.Animation.ModelRoot == kForm.ModelRoot)
                {
                    return true;
                }
                else 
                {
                    string OldModelRoot = MFramework.Instance.Animation.ModelRoot;
                    MFramework.Instance.Animation.SetModelPathAndRoot(
                        MFramework.Instance.Animation.ModelPath,
                        kForm.ModelRoot);
                    ArrayList kConflicts = MFramework.Instance.Animation.GetModelRootConflicts();
                    if (kConflicts.Count != 0)
                    {
                        string [] strVariables = new string[2];
                        strVariables[0] = kForm.ModelRoot;
                        strVariables[1] = MessageBoxManager.CreateBulletedList(kConflicts);
                    
                        DialogResult kYesNoResult = MessageBoxManager
                            .DoMessageBox("RootInterpolatorMismatches.rtf", 
                            "Change Model Root Warning",
                            MessageBoxButtons.YesNo,
                            MessageBoxIcon.Question, strVariables);

                        if (kYesNoResult == DialogResult.No)
                        {
                            MFramework.Instance.Animation.SetModelPathAndRoot(
                                MFramework.Instance.Animation.ModelPath,
                                OldModelRoot);
                        }
                    }
                }
            }
            return true;
        }

        #endregion

    }
}
