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
using System.Diagnostics;
using NiManagedToolInterface;

namespace AnimationToolUI
{
	/// <summary>
	/// Summary description for TransitionChainEditForm.
	/// </summary>
	public class TransitionChainEditForm : System.Windows.Forms.Form
	{
        public ArrayList m_aSequences;
        private MSequence m_seqSrc;
        private MSequence m_seqDest;
        private ArrayList m_aPossibleSequences;
        private ArrayList m_aOriginalSequences;
        private bool m_bTransBoth;
        private System.Windows.Forms.GroupBox gbPossibleSequences;
        private System.Windows.Forms.ListBox lbPossibleSequences;
        private System.Windows.Forms.GroupBox gbCurrentChain;
        private System.Windows.Forms.Label lblArrow2;
        private System.Windows.Forms.ImageList ilArrows;
        private System.Windows.Forms.Label lblArrow1;
        private System.Windows.Forms.TextBox tbSource;
        private System.Windows.Forms.GroupBox gbIntermediateSequences;
        private OOGroup.Windows.Forms.ImageButton btnPush;
        private OOGroup.Windows.Forms.ImageButton btnPop;
        private System.Windows.Forms.ListView lvIntermediateSequences;
        private System.Windows.Forms.TextBox tbDestination;
        private System.Windows.Forms.Button btnOK;
        private System.Windows.Forms.Button btnCancel;
        private System.Windows.Forms.ColumnHeader columnHeader1;
        private System.Windows.Forms.RadioButton rbTransLastOnly;
        private System.Windows.Forms.RadioButton rbTransBoth;
        private System.Windows.Forms.ToolTip ttChainEdit;
        private System.ComponentModel.IContainer components;

		public TransitionChainEditForm(ArrayList Sequences)
		{
			//
			// Required for Windows Form Designer support
			//
			InitializeComponent();

            m_aSequences = Sequences;
            m_aPossibleSequences = new ArrayList();
            m_seqSrc = (MSequence) Sequences[0];
            m_seqDest = (MSequence) Sequences[Sequences.Count - 1];

            m_aOriginalSequences = new ArrayList(Sequences);
            m_bTransBoth = false;
        }

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		protected override void Dispose( bool disposing )
		{
			if( disposing )
			{
				if(components != null)
				{
					components.Dispose();
				}
			}
			base.Dispose( disposing );
		}

		#region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
            this.components = new System.ComponentModel.Container();
            System.Resources.ResourceManager resources = new System.Resources.ResourceManager(typeof(TransitionChainEditForm));
            this.gbPossibleSequences = new System.Windows.Forms.GroupBox();
            this.rbTransBoth = new System.Windows.Forms.RadioButton();
            this.rbTransLastOnly = new System.Windows.Forms.RadioButton();
            this.lbPossibleSequences = new System.Windows.Forms.ListBox();
            this.gbCurrentChain = new System.Windows.Forms.GroupBox();
            this.lvIntermediateSequences = new System.Windows.Forms.ListView();
            this.columnHeader1 = new System.Windows.Forms.ColumnHeader();
            this.lblArrow2 = new System.Windows.Forms.Label();
            this.ilArrows = new System.Windows.Forms.ImageList(this.components);
            this.lblArrow1 = new System.Windows.Forms.Label();
            this.tbSource = new System.Windows.Forms.TextBox();
            this.tbDestination = new System.Windows.Forms.TextBox();
            this.gbIntermediateSequences = new System.Windows.Forms.GroupBox();
            this.btnOK = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.btnPush = new OOGroup.Windows.Forms.ImageButton();
            this.btnPop = new OOGroup.Windows.Forms.ImageButton();
            this.ttChainEdit = new System.Windows.Forms.ToolTip(this.components);
            this.gbPossibleSequences.SuspendLayout();
            this.gbCurrentChain.SuspendLayout();
            this.SuspendLayout();
            // 
            // gbPossibleSequences
            // 
            this.gbPossibleSequences.Controls.Add(this.rbTransBoth);
            this.gbPossibleSequences.Controls.Add(this.rbTransLastOnly);
            this.gbPossibleSequences.Controls.Add(this.lbPossibleSequences);
            this.gbPossibleSequences.Location = new System.Drawing.Point(8, 16);
            this.gbPossibleSequences.Name = "gbPossibleSequences";
            this.gbPossibleSequences.Size = new System.Drawing.Size(216, 328);
            this.gbPossibleSequences.TabIndex = 0;
            this.gbPossibleSequences.TabStop = false;
            this.gbPossibleSequences.Text = "Possible Next Sequences:";
            // 
            // rbTransBoth
            // 
            this.rbTransBoth.Location = new System.Drawing.Point(16, 280);
            this.rbTransBoth.Name = "rbTransBoth";
            this.rbTransBoth.Size = new System.Drawing.Size(184, 40);
            this.rbTransBoth.TabIndex = 2;
            this.rbTransBoth.Text = "Show only transitions from last intermediate sequence to destination sequence";
            this.ttChainEdit.SetToolTip(this.rbTransBoth, "Select to show only sequences that are valid to transition\nto from the last inter" +
                "mediate sequence and from which it is\nvalid to transition to the destination seq" +
                "uence.");
            this.rbTransBoth.CheckedChanged += new System.EventHandler(this.rbTransBoth_CheckedChanged);
            // 
            // rbTransLastOnly
            // 
            this.rbTransLastOnly.Location = new System.Drawing.Point(16, 240);
            this.rbTransLastOnly.Name = "rbTransLastOnly";
            this.rbTransLastOnly.Size = new System.Drawing.Size(184, 32);
            this.rbTransLastOnly.TabIndex = 1;
            this.rbTransLastOnly.Text = "Show all transitions from last intermediate sequence";
            this.ttChainEdit.SetToolTip(this.rbTransLastOnly, "Select to show all sequences that are valid to transition\nto from the last interm" +
                "ediate sequence (or source sequence).");
            // 
            // lbPossibleSequences
            // 
            this.lbPossibleSequences.Location = new System.Drawing.Point(16, 24);
            this.lbPossibleSequences.Name = "lbPossibleSequences";
            this.lbPossibleSequences.Size = new System.Drawing.Size(184, 212);
            this.lbPossibleSequences.TabIndex = 0;
            this.ttChainEdit.SetToolTip(this.lbPossibleSequences, "Double-click a sequence to add it to the chain.");
            this.lbPossibleSequences.DoubleClick += new System.EventHandler(this.lbPossibleSequences_DoubleClick);
            // 
            // gbCurrentChain
            // 
            this.gbCurrentChain.Controls.Add(this.lvIntermediateSequences);
            this.gbCurrentChain.Controls.Add(this.lblArrow2);
            this.gbCurrentChain.Controls.Add(this.lblArrow1);
            this.gbCurrentChain.Controls.Add(this.tbSource);
            this.gbCurrentChain.Controls.Add(this.tbDestination);
            this.gbCurrentChain.Controls.Add(this.gbIntermediateSequences);
            this.gbCurrentChain.Location = new System.Drawing.Point(336, 16);
            this.gbCurrentChain.Name = "gbCurrentChain";
            this.gbCurrentChain.Size = new System.Drawing.Size(216, 328);
            this.gbCurrentChain.TabIndex = 3;
            this.gbCurrentChain.TabStop = false;
            this.gbCurrentChain.Text = "Current Chain:";
            // 
            // lvIntermediateSequences
            // 
            this.lvIntermediateSequences.AutoArrange = false;
            this.lvIntermediateSequences.Columns.AddRange(new System.Windows.Forms.ColumnHeader[] {
                                                                                                      this.columnHeader1});
            this.lvIntermediateSequences.HeaderStyle = System.Windows.Forms.ColumnHeaderStyle.None;
            this.lvIntermediateSequences.Location = new System.Drawing.Point(24, 104);
            this.lvIntermediateSequences.MultiSelect = false;
            this.lvIntermediateSequences.Name = "lvIntermediateSequences";
            this.lvIntermediateSequences.Size = new System.Drawing.Size(168, 136);
            this.lvIntermediateSequences.TabIndex = 3;
            this.lvIntermediateSequences.View = System.Windows.Forms.View.Details;
            // 
            // columnHeader1
            // 
            this.columnHeader1.Width = 150;
            // 
            // lblArrow2
            // 
            this.lblArrow2.ImageIndex = 0;
            this.lblArrow2.ImageList = this.ilArrows;
            this.lblArrow2.Location = new System.Drawing.Point(96, 248);
            this.lblArrow2.Name = "lblArrow2";
            this.lblArrow2.Size = new System.Drawing.Size(24, 24);
            this.lblArrow2.TabIndex = 4;
            // 
            // ilArrows
            // 
            this.ilArrows.ImageSize = new System.Drawing.Size(16, 16);
            this.ilArrows.ImageStream = ((System.Windows.Forms.ImageListStreamer)(resources.GetObject("ilArrows.ImageStream")));
            this.ilArrows.TransparentColor = System.Drawing.Color.Transparent;
            // 
            // lblArrow1
            // 
            this.lblArrow1.ImageIndex = 0;
            this.lblArrow1.ImageList = this.ilArrows;
            this.lblArrow1.Location = new System.Drawing.Point(96, 48);
            this.lblArrow1.Name = "lblArrow1";
            this.lblArrow1.Size = new System.Drawing.Size(24, 24);
            this.lblArrow1.TabIndex = 1;
            // 
            // tbSource
            // 
            this.tbSource.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.tbSource.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.tbSource.Location = new System.Drawing.Point(16, 24);
            this.tbSource.Name = "tbSource";
            this.tbSource.ReadOnly = true;
            this.tbSource.Size = new System.Drawing.Size(184, 20);
            this.tbSource.TabIndex = 0;
            this.tbSource.TabStop = false;
            this.tbSource.Text = "Source";
            this.ttChainEdit.SetToolTip(this.tbSource, "The source sequence for the chain transition.");
            // 
            // tbDestination
            // 
            this.tbDestination.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.tbDestination.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.tbDestination.Location = new System.Drawing.Point(16, 280);
            this.tbDestination.Name = "tbDestination";
            this.tbDestination.ReadOnly = true;
            this.tbDestination.Size = new System.Drawing.Size(184, 20);
            this.tbDestination.TabIndex = 5;
            this.tbDestination.TabStop = false;
            this.tbDestination.Text = "Destination";
            this.ttChainEdit.SetToolTip(this.tbDestination, "The destination sequence for the chain transition.");
            // 
            // gbIntermediateSequences
            // 
            this.gbIntermediateSequences.Location = new System.Drawing.Point(16, 80);
            this.gbIntermediateSequences.Name = "gbIntermediateSequences";
            this.gbIntermediateSequences.Size = new System.Drawing.Size(184, 168);
            this.gbIntermediateSequences.TabIndex = 2;
            this.gbIntermediateSequences.TabStop = false;
            this.gbIntermediateSequences.Text = "Intermediate Sequences:";
            // 
            // btnOK
            // 
            this.btnOK.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnOK.Location = new System.Drawing.Point(188, 360);
            this.btnOK.Name = "btnOK";
            this.btnOK.Size = new System.Drawing.Size(80, 32);
            this.btnOK.TabIndex = 4;
            this.btnOK.Text = "OK";
            this.btnOK.Click += new System.EventHandler(this.btnOK_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.btnCancel.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnCancel.Location = new System.Drawing.Point(292, 360);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(80, 32);
            this.btnCancel.TabIndex = 5;
            this.btnCancel.Text = "Cancel";
            // 
            // btnPush
            // 
            this.btnPush.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnPush.ImageIndex = 1;
            this.btnPush.ImageList = this.ilArrows;
            this.btnPush.Location = new System.Drawing.Point(240, 128);
            this.btnPush.Name = "btnPush";
            this.btnPush.Size = new System.Drawing.Size(80, 32);
            this.btnPush.TabIndex = 1;
            this.ttChainEdit.SetToolTip(this.btnPush, "Click to add the currently selected sequence to the chain.");
            this.btnPush.Click += new System.EventHandler(this.btnPush_Click);
            // 
            // btnPop
            // 
            this.btnPop.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnPop.ImageIndex = 2;
            this.btnPop.ImageList = this.ilArrows;
            this.btnPop.Location = new System.Drawing.Point(240, 176);
            this.btnPop.Name = "btnPop";
            this.btnPop.Size = new System.Drawing.Size(80, 32);
            this.btnPop.TabIndex = 2;
            this.ttChainEdit.SetToolTip(this.btnPop, "Click to remove the last intermediate sequence from the chain.");
            this.btnPop.Click += new System.EventHandler(this.btnPop_Click);
            // 
            // TransitionChainEditForm
            // 
            this.AcceptButton = this.btnOK;
            this.AutoScaleBaseSize = new System.Drawing.Size(5, 13);
            this.CancelButton = this.btnCancel;
            this.ClientSize = new System.Drawing.Size(560, 400);
            this.ControlBox = false;
            this.Controls.Add(this.btnPop);
            this.Controls.Add(this.btnPush);
            this.Controls.Add(this.btnCancel);
            this.Controls.Add(this.btnOK);
            this.Controls.Add(this.gbPossibleSequences);
            this.Controls.Add(this.gbCurrentChain);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "TransitionChainEditForm";
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Edit Chain Dialog";
            this.Closing += new System.ComponentModel.CancelEventHandler(this.TransitionChainEditForm_Closing);
            this.Load += new System.EventHandler(this.TransitionChainEditForm_Load);
            this.gbPossibleSequences.ResumeLayout(false);
            this.gbCurrentChain.ResumeLayout(false);
            this.ResumeLayout(false);

        }
		#endregion

        private void TransitionChainEditForm_Load(object sender,
            System.EventArgs e)
        {
            // Initialize button images.
            btnPush.SetImage((Bitmap) btnPush.ImageList.Images
                [btnPush.ImageIndex]);
            btnPop.SetImage((Bitmap) btnPop.ImageList.Images
                [btnPop.ImageIndex]);

            rbTransLastOnly.Checked = !m_bTransBoth;
            rbTransBoth.Checked = m_bTransBoth;
            tbSource.Text = m_seqSrc.Name + "   (Source Sequence)";
            tbDestination.Text = m_seqDest.Name + "   (Destination Sequence)";
            UpdateChain();
        }

        public ArrayList CollectNonexistentTransitions()
        {
            // List should be of the following form:
            // SequenceFrom, SequenceTo, SequenceFrom, SequenceTo
            ArrayList list = new ArrayList();
            for (int i = 1; i < m_aSequences.Count; i++)
            {
                MSequence seqFrom = (MSequence) m_aSequences[i-1];
                MSequence seqTo = (MSequence) m_aSequences[i];

                MTransition tran = seqFrom.GetTransition(seqTo.SequenceID);
                if (tran == null)
                {
                    list.Add(seqFrom);
                    list.Add(seqTo);
                }
                else if (tran.Type == MTransition.TransitionType.Trans_None)
                {
                    list.Add(seqFrom);
                    list.Add(seqTo);
                }
            }

            return list;
        }

        public void ConvertTransition(MTransition tran)
        {
            if (DialogResult != DialogResult.OK)
            {
                return;
            }

            Debug.Assert(tran.Source == m_seqSrc);
            Debug.Assert(tran.Destination == m_seqDest);
            
            AnimationHelpers.ConvertChainTransition(tran, m_aSequences);
        }

        private void btnOK_Click(object sender, System.EventArgs e)
        {
            if (m_aOriginalSequences.Count == m_aSequences.Count)
            {
                bool bAllSame = true;
                for (int i = 0; i < m_aSequences.Count; i++)
                {
                    MSequence kSeq = (MSequence) m_aSequences[i];
                    MSequence kOrigSeq = (MSequence) m_aOriginalSequences[i];

                    if (kSeq.SequenceID != kOrigSeq.SequenceID)
                    {
                        bAllSame = false;
                        break;
                    }
                }

                if (bAllSame && m_aOriginalSequences.Count != 2)
                {
                    DialogResult = DialogResult.Cancel;
                    return;
                }
            }

            DialogResult = DialogResult.OK;
        }

        private bool ValidateChain()
        {
            for (int i = 0; i < m_aSequences.Count - 1; i++)
            {
                MSequence seqFrom = (MSequence) m_aSequences[i];
                MSequence seqTo = (MSequence) m_aSequences[i+1];
                bool bAllowNull = false;
                if (i == m_aSequences.Count - 2)
                {
                    if (seqFrom.SequenceID == ((MSequence)m_aSequences[0]).SequenceID)
                    {
                        if (seqTo.SequenceID == 
                            ((MSequence)m_aSequences[m_aSequences.Count - 1]).SequenceID)
                        {
                            // In this case, our last transition is recursive...
                            // we can't allow this.
                            return false;
                        }
                    }
                    else if (seqFrom.SequenceID == 
                        ((MSequence)m_aSequences[m_aSequences.Count -1]).SequenceID)
                    {
                        // The last 
                        return false;
                    }

                    bAllowNull = true;
                }
                if (!ValidateLinkInChain(seqFrom, seqTo, bAllowNull))
                {
                    return false;
                }
            }

            return true;
        }

        private bool ValidateLinkInChain(MSequence seqFrom, MSequence seqTo,
            bool bAllowNull)
        {
            MTransition tran = seqFrom.GetTransition(seqTo.SequenceID);
            return IsValidTransition(tran, bAllowNull);
        }

        private bool IsValidTransition(MTransition tran, bool bAllowNull)
        {
            if (!bAllowNull && tran == null)
            {
                return false;
            }

            if (tran == null)
                return true;

            // Do not show invalid transitions
            if (tran.Type == MTransition.TransitionType.Trans_None)
            {
                return false;
            }

            // Do not show chain transitions
            if (tran.Type == MTransition.TransitionType.Trans_Chain)
            {
                return false;
            }

            return true;
        }

        private void UpdateChain()
        {
            lvIntermediateSequences.Items.Clear();
            for (int i = 0; i < m_aSequences.Count; i++)
            {
                if (i == 0 || i == m_aSequences.Count - 1)
                {
                    continue;
                }
                lvIntermediateSequences.Items.Add(((MSequence)
                    m_aSequences[i]).Name);
            }

            if (m_aSequences.Count == 2)
            {
                btnPop.Enabled = false;
            }
            else
            {
                btnPop.Enabled = true;
            }

            UpdatePossibleSequences(
                (MSequence) m_aSequences[m_aSequences.Count - 2],
                (MSequence) m_aSequences[m_aSequences.Count - 1]);
        }

        private void UpdatePossibleSequences(MSequence seqCurrent,
            MSequence seqNext)
        {
            m_aPossibleSequences.Clear();
            lbPossibleSequences.Items.Clear();
            
            foreach (MSequence seqTransDestination in
                MFramework.Instance.Animation.Sequences)
            {
                if (seqCurrent == seqTransDestination)
                {
                    continue;
                }

                if (seqCurrent == m_seqSrc && seqTransDestination == m_seqDest)
                {
                    continue;
                }

                MTransition tran = seqCurrent.GetTransition(
                    seqTransDestination.SequenceID);
                if (!IsValidTransition(tran, false))
                {
                    continue;
                }

                // Do not show terminal (dead-end) transitions, unless it
                // matches the final destination.
                if (seqTransDestination != seqNext &&
                    (seqTransDestination.Transitions == null ||
                    seqTransDestination.Transitions.Length == 0))
                {
                    continue;
                }
                
                if (m_bTransBoth &&
                    !ValidateLinkInChain(seqTransDestination, seqNext, false))
                {
                    continue;
                }            

                m_aPossibleSequences.Add(seqTransDestination);
            }

            foreach(MSequence seq in m_aPossibleSequences)
            {
                lbPossibleSequences.Items.Add(seq);
            }

            if (lbPossibleSequences.Items.Count > 0)
            {
                lbPossibleSequences.SelectedIndex = 0;
                btnPush.Enabled = true;
            }
            else
            {
                btnPush.Enabled = false;
            }
        }

        private void btnPush_Click(object sender, System.EventArgs e)
        {
            if (m_aPossibleSequences.Count > 0)
            {
                m_aSequences.Insert(m_aSequences.Count - 1, 
                    m_aPossibleSequences[lbPossibleSequences.SelectedIndex]);
                UpdateChain();
            }
        }

        private void btnPop_Click(object sender, System.EventArgs e)
        {
            if (m_aSequences.Count > 2)
            {
                m_aSequences.RemoveAt(m_aSequences.Count - 2);
                UpdateChain();
            }

            if (m_aSequences.Count == 2)
            {
                btnPop.Enabled = false;
            }
            else
            {
                btnPop.Enabled = true;
            }
        }

        private void TransitionChainEditForm_Closing(object sender,
            System.ComponentModel.CancelEventArgs e)
        {
            if (DialogResult == DialogResult.OK)
            {
                int iCount = m_aSequences.Count;

                if (iCount <= 2)
                {
                    MessageBoxManager.DoMessageBox("TooFewIntermediates.rtf",
                        "Too few intermediate sequences.", MessageBoxButtons.OK,
                        MessageBoxIcon.Error, null);
                    e.Cancel = true;
                    DialogResult = DialogResult.Cancel;
                }
                else if (!ValidateChain())
                {
                    string[] astrVariables =
                        {
                            ((MSequence) m_aSequences[iCount - 2]).Name,
                            ((MSequence) m_aSequences[iCount - 1]).Name
                        };

                    if (astrVariables[0] == astrVariables[1])
                    {
                        // Failed because the last sequences were identical
                        MessageBoxManager.DoMessageBox("InvalidTransitionError.rtf",
                            "Invalid Transition Found", MessageBoxButtons.OK,
                            MessageBoxIcon.Error, astrVariables);
                    }
                    else
                    {
                        // Failed because this was a nested chain.
                        MessageBoxManager.DoMessageBox("NestedChainError.rtf",
                            "Nested Chain Found", MessageBoxButtons.OK,
                            MessageBoxIcon.Error, astrVariables);
                    }
                    e.Cancel = true;
                    DialogResult = DialogResult.Cancel;
                }
                else
                {
                    ArrayList aNonExistent = CollectNonexistentTransitions();
                    if (aNonExistent.Count > 0)
                    {
                        string[] strVariables = new string[1];
                        for (int i = 1; i < aNonExistent.Count; i += 2)
                        {
                            MSequence seqFrom = (MSequence)
                                aNonExistent[i - 1];
                            MSequence seqTo = (MSequence) aNonExistent[i];

                            strVariables[0] += "\"" + seqFrom.Name +
                                "\" to \"" + seqTo.Name + "\"\\par\n";
                        }

                        DialogResult drOKCancel = MessageBoxManager
                            .DoMessageBox("ChainCreateDefaultTransitions.rtf", 
                            "Non-Existent Transitions Found Warning",
                            MessageBoxButtons.OKCancel,
                            MessageBoxIcon.Warning, strVariables);

                        if (drOKCancel == DialogResult.OK)
                        {
                            for (int i = 1; i < aNonExistent.Count; i += 2)
                            {
                                MSequence seqFrom = (MSequence)
                                    aNonExistent[i - 1];
                                MSequence seqTo = (MSequence) aNonExistent[i];

                                if (seqFrom.CanSyncTo(seqTo))
                                {
                                    MFramework.Instance.Animation
                                        .AddTransition(seqFrom.SequenceID,
                                        seqTo.SequenceID, MTransition
                                        .TransitionType.Trans_DefaultSync,
                                        0.0f);
                                }
                                else
                                {
                                    MFramework.Instance.Animation
                                        .AddTransition(seqFrom.SequenceID,
                                        seqTo.SequenceID, MTransition
                                        .TransitionType.Trans_DefaultNonSync,
                                        0.0f);
                                }
                            }
                        }
                        else
                        {
                            e.Cancel = true;
                            DialogResult = DialogResult.Cancel;
                        }
                    }
                }
            }
        }
        
        private void lbPossibleSequences_DoubleClick(object sender,
            System.EventArgs e)
        {
            btnPush_Click(this, null);
        }

        private void rbTransBoth_CheckedChanged(object sender,
            System.EventArgs e)
        {        
            m_bTransBoth = rbTransBoth.Checked;
            UpdateChain();
        }
	}
}
