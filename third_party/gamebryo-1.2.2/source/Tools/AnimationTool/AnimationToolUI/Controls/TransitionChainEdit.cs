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
using System.Collections;
using System.ComponentModel;
using System.Drawing;
using System.Data;
using System.Windows.Forms;
using System.Diagnostics;
using NiManagedToolInterface;

namespace AnimationToolUI
{
	/// <summary>
	/// Summary description for TransitionChainEdit.
	/// </summary>
	public class TransitionChainEdit : System.Windows.Forms.UserControl
	{
        private System.Windows.Forms.GroupBox gbChainControls;
        private System.Windows.Forms.TextBox tbChain;
        private MTransition m_Tran;
        private System.Windows.Forms.RadioButton rbInSeconds;
        private System.Windows.Forms.GroupBox gbDuration;
        private System.Windows.Forms.RadioButton rbEndOfSequence;
        private System.Windows.Forms.TextBox tbSelectedSequence;
        private System.Windows.Forms.Button btnEditChainSequence;
        private System.Windows.Forms.ListBox lbChainSequence;
        private System.Windows.Forms.ImageList ilPlusMinus;
        private System.Windows.Forms.ToolTip ttChainEdit;
        private AnimationToolUI.NumericSlider nsDuration;
        private System.ComponentModel.IContainer components;
        private static uint NumInstances = 0;
        private bool InitialDragPlayState;

		public TransitionChainEdit(MTransition Tran)
		{
			// This call is required by the Windows.Forms Form Designer.
			InitializeComponent();
            Debug.Assert(NumInstances == 0);
            NumInstances++;
            m_Tran = Tran;
            
            Debug.Assert(m_Tran.Type == 
                MTransition.TransitionType.Trans_Chain);
		}

		/// <summary> 
		/// Clean up any resources being used.
		/// </summary>
		protected override void Dispose( bool disposing )
		{
			if( disposing )
			{
                NumInstances--;
                Debug.Assert(NumInstances == 0, "There should only ever be one un-disposed" + 
                    " version of this class in memory at a time.");
                if(components != null)
				{
					components.Dispose();
				}
			}
			base.Dispose( disposing );
		}

		#region Component Designer generated code
		/// <summary> 
		/// Required method for Designer support - do not modify 
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
            this.components = new System.ComponentModel.Container();
            System.Resources.ResourceManager resources = new System.Resources.ResourceManager(typeof(TransitionChainEdit));
            this.gbChainControls = new System.Windows.Forms.GroupBox();
            this.gbDuration = new System.Windows.Forms.GroupBox();
            this.rbEndOfSequence = new System.Windows.Forms.RadioButton();
            this.rbInSeconds = new System.Windows.Forms.RadioButton();
            this.nsDuration = new AnimationToolUI.NumericSlider();
            this.btnEditChainSequence = new System.Windows.Forms.Button();
            this.lbChainSequence = new System.Windows.Forms.ListBox();
            this.tbSelectedSequence = new System.Windows.Forms.TextBox();
            this.tbChain = new System.Windows.Forms.TextBox();
            this.ilPlusMinus = new System.Windows.Forms.ImageList(this.components);
            this.ttChainEdit = new System.Windows.Forms.ToolTip(this.components);
            this.gbChainControls.SuspendLayout();
            this.gbDuration.SuspendLayout();
            this.SuspendLayout();
            // 
            // gbChainControls
            // 
            this.gbChainControls.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.gbChainControls.Controls.Add(this.gbDuration);
            this.gbChainControls.Controls.Add(this.btnEditChainSequence);
            this.gbChainControls.Controls.Add(this.lbChainSequence);
            this.gbChainControls.Controls.Add(this.tbSelectedSequence);
            this.gbChainControls.Controls.Add(this.tbChain);
            this.gbChainControls.Location = new System.Drawing.Point(5, 5);
            this.gbChainControls.Name = "gbChainControls";
            this.gbChainControls.Size = new System.Drawing.Size(214, 371);
            this.gbChainControls.TabIndex = 0;
            this.gbChainControls.TabStop = false;
            this.gbChainControls.Text = "Chain  Controls";
            // 
            // gbDuration
            // 
            this.gbDuration.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.gbDuration.Controls.Add(this.rbEndOfSequence);
            this.gbDuration.Controls.Add(this.rbInSeconds);
            this.gbDuration.Controls.Add(this.nsDuration);
            this.gbDuration.Location = new System.Drawing.Point(8, 256);
            this.gbDuration.Name = "gbDuration";
            this.gbDuration.Size = new System.Drawing.Size(198, 104);
            this.gbDuration.TabIndex = 4;
            this.gbDuration.TabStop = false;
            this.gbDuration.Text = "Time until next sequence in chain is triggered";
            // 
            // rbEndOfSequence
            // 
            this.rbEndOfSequence.Location = new System.Drawing.Point(16, 72);
            this.rbEndOfSequence.Name = "rbEndOfSequence";
            this.rbEndOfSequence.Size = new System.Drawing.Size(112, 24);
            this.rbEndOfSequence.TabIndex = 2;
            this.rbEndOfSequence.Text = "End of Sequence";
            this.ttChainEdit.SetToolTip(this.rbEndOfSequence, "Select to wait until the end of this sequence before\ntransitioning to the next se" +
                "quence in the chain.");
            this.rbEndOfSequence.CheckedChanged += new System.EventHandler(this.rbEndOfSequence_CheckedChanged);
            // 
            // rbInSeconds
            // 
            this.rbInSeconds.Location = new System.Drawing.Point(16, 32);
            this.rbInSeconds.Name = "rbInSeconds";
            this.rbInSeconds.Size = new System.Drawing.Size(80, 24);
            this.rbInSeconds.TabIndex = 0;
            this.rbInSeconds.Text = "In Seconds";
            this.ttChainEdit.SetToolTip(this.rbInSeconds, "Select to wait a specified duration in seconds before\ntransitioning to the next s" +
                "equence in the chain.");
            this.rbInSeconds.CheckedChanged += new System.EventHandler(this.rbInSeconds_CheckedChanged);
            // 
            // nsDuration
            // 
            this.nsDuration.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.nsDuration.DecimalPlaces = 5;
            this.nsDuration.EnableMeter = true;
            this.nsDuration.EnablePopup = true;
            this.nsDuration.Increment = new System.Decimal(new int[] {
                                                                         5,
                                                                         0,
                                                                         0,
                                                                         196608});
            this.nsDuration.Location = new System.Drawing.Point(112, 32);
            this.nsDuration.Maximum = new System.Decimal(new int[] {
                                                                       5,
                                                                       0,
                                                                       0,
                                                                       0});
            this.nsDuration.MeterLeftColor = System.Drawing.SystemColors.ActiveCaption;
            this.nsDuration.MeterRightColor = System.Drawing.SystemColors.Control;
            this.nsDuration.Minimum = new System.Decimal(new int[] {
                                                                       0,
                                                                       0,
                                                                       0,
                                                                       0});
            this.nsDuration.Name = "nsDuration";
            this.nsDuration.PopupHeight = 16;
            this.nsDuration.ReadOnly = false;
            this.nsDuration.Size = new System.Drawing.Size(80, 28);
            this.nsDuration.TabIndex = 1;
            this.nsDuration.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.nsDuration.Value = new System.Decimal(new int[] {
                                                                     0,
                                                                     0,
                                                                     0,
                                                                     0});
            this.nsDuration.BeginValueDrag += new AnimationToolUI.ValueChangedEventHandler(this.nsDuration_BeginValueDrag);
            this.nsDuration.EndValueDrag += new AnimationToolUI.ValueChangedEventHandler(this.nsDuration_EndValueDrag);
            this.nsDuration.ValueChanged += new AnimationToolUI.ValueChangedEventHandler(this.nsDuration_ValueChanged);
            // 
            // btnEditChainSequence
            // 
            this.btnEditChainSequence.Anchor = System.Windows.Forms.AnchorStyles.Top;
            this.btnEditChainSequence.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnEditChainSequence.Location = new System.Drawing.Point(57, 192);
            this.btnEditChainSequence.Name = "btnEditChainSequence";
            this.btnEditChainSequence.Size = new System.Drawing.Size(101, 24);
            this.btnEditChainSequence.TabIndex = 2;
            this.btnEditChainSequence.Text = "Edit Chain";
            this.ttChainEdit.SetToolTip(this.btnEditChainSequence, "Click to edit this chain.");
            this.btnEditChainSequence.Click += new System.EventHandler(this.btnEditChainSequence_Click);
            // 
            // lbChainSequence
            // 
            this.lbChainSequence.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.lbChainSequence.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.lbChainSequence.Location = new System.Drawing.Point(28, 48);
            this.lbChainSequence.Name = "lbChainSequence";
            this.lbChainSequence.Size = new System.Drawing.Size(158, 132);
            this.lbChainSequence.TabIndex = 1;
            this.ttChainEdit.SetToolTip(this.lbChainSequence, "Select a sequence in the chain to see its properties below.");
            this.lbChainSequence.SelectedIndexChanged += new System.EventHandler(this.lbChainSequence_SelectedIndexChanged);
            // 
            // tbSelectedSequence
            // 
            this.tbSelectedSequence.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.tbSelectedSequence.BackColor = System.Drawing.SystemColors.Info;
            this.tbSelectedSequence.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.tbSelectedSequence.Location = new System.Drawing.Point(8, 232);
            this.tbSelectedSequence.Name = "tbSelectedSequence";
            this.tbSelectedSequence.ReadOnly = true;
            this.tbSelectedSequence.Size = new System.Drawing.Size(198, 20);
            this.tbSelectedSequence.TabIndex = 3;
            this.tbSelectedSequence.TabStop = false;
            this.tbSelectedSequence.Text = "Selected Sequence";
            this.tbSelectedSequence.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // tbChain
            // 
            this.tbChain.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.tbChain.BackColor = System.Drawing.SystemColors.Info;
            this.tbChain.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.tbChain.Location = new System.Drawing.Point(8, 16);
            this.tbChain.Name = "tbChain";
            this.tbChain.ReadOnly = true;
            this.tbChain.Size = new System.Drawing.Size(198, 20);
            this.tbChain.TabIndex = 0;
            this.tbChain.TabStop = false;
            this.tbChain.Text = "Chain Sequence";
            this.tbChain.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // ilPlusMinus
            // 
            this.ilPlusMinus.ImageSize = new System.Drawing.Size(16, 16);
            this.ilPlusMinus.ImageStream = ((System.Windows.Forms.ImageListStreamer)(resources.GetObject("ilPlusMinus.ImageStream")));
            this.ilPlusMinus.TransparentColor = System.Drawing.Color.White;
            // 
            // TransitionChainEdit
            // 
            this.Controls.Add(this.gbChainControls);
            this.DockPadding.All = 5;
            this.Name = "TransitionChainEdit";
            this.Size = new System.Drawing.Size(224, 384);
            this.Load += new System.EventHandler(this.TransitionChainEdit_Load);
            this.gbChainControls.ResumeLayout(false);
            this.gbDuration.ResumeLayout(false);
            this.ResumeLayout(false);

        }
		#endregion

        private void TransitionChainEdit_Load(object sender, System.EventArgs e)
        {
            InitTransitionChainEdit();
        }

        private void InitTransitionChainEdit()
        {
            lbChainSequence.Items.Clear();

            lbChainSequence.Items.Add(m_Tran.Source.Name);

            foreach (MTransition.MChainInfo chain in m_Tran.ChainInfo)
            {
                lbChainSequence.Items.Add(GetListBoxEntryString(chain));
            }

            lbChainSequence.Items.Add(m_Tran.Destination.Name);
            lbChainSequence.SelectedIndex = 0;
        }

        private string GetListBoxEntryString(MTransition.MChainInfo chain)
        {
            MSequence kSequence = MFramework.Instance.Animation
                .GetSequence(chain.SequenceID);
            string strEntry = kSequence.Name + " (";
            if (chain.Duration == MTransition.MChainInfo.MAX_DURATION)
            {
                strEntry += "End";
            }
            else
            {
                strEntry += chain.Duration.ToString("f3");
            }
            strEntry += ")";

            return strEntry;
        }

        private void lbChainSequence_SelectedIndexChanged(object sender,
            System.EventArgs e)
        {
            if (lbChainSequence.SelectedIndex > 0 &&
                lbChainSequence.SelectedIndex < m_Tran.ChainInfo.Length + 1)
            {
                gbDuration.Enabled = true;

                float fDuration = m_Tran.ChainInfo[lbChainSequence
                    .SelectedIndex - 1].Duration;
                if (fDuration == MTransition.MChainInfo.MAX_DURATION)
                {
                    rbInSeconds.Checked = false;
                    rbEndOfSequence.Checked = true;
                }
                else
                {
                    nsDuration.Value = Convert.ToDecimal(fDuration);
                    rbInSeconds.Checked = true;
                    rbEndOfSequence.Checked = false;
                }
            }
            else
            {
                gbDuration.Enabled = false;
            }
        }

        private void btnEditChainSequence_Click(object sender,
            System.EventArgs e)
        {
            ArrayList Sequences = new ArrayList(lbChainSequence.Items.Count);

            Sequences.Add(m_Tran.Source);

            foreach (MTransition.MChainInfo chain in m_Tran.ChainInfo)
            {
                MSequence kSequence = MFramework.Instance.Animation
                    .GetSequence(chain.SequenceID);
                Sequences.Add(kSequence);
            }

            Sequences.Add(m_Tran.Destination);
            
            TransitionChainEditForm kForm = new TransitionChainEditForm(
                Sequences);
            DialogResult kRes = kForm.ShowDialog();
            if (kRes == DialogResult.OK)
            {
                kForm.ConvertTransition(m_Tran);
                InitTransitionChainEdit();
                Invalidate(true);
            }        
        }

        private void rbInSeconds_CheckedChanged(object sender,
            System.EventArgs e)
        {
            if (rbInSeconds.Checked)
            {
                nsDuration.Enabled = true;
                nsDuration_ValueChanged(nsDuration, nsDuration.Value);
            }
            else
            {
                nsDuration.Enabled = false;
            }
        }

        private void nsDuration_ValueChanged(object sender,
            decimal Value)
        {
            int iSelIndex = lbChainSequence.SelectedIndex;
            if (nsDuration.Enabled && iSelIndex > 0 &&
                iSelIndex < m_Tran.ChainInfo.Length + 1)
            {
                MTransition.MChainInfo chain = m_Tran.ChainInfo[iSelIndex -
                    1];
                if (nsDuration.Value != Convert.ToDecimal(chain.Duration))
                {
                    chain.Duration = (float) nsDuration.Value;
                    lbChainSequence.Items[iSelIndex] = GetListBoxEntryString(
                        chain);
                    lbChainSequence.SelectedIndex = iSelIndex;
                }
            }
        }

        private void rbEndOfSequence_CheckedChanged(object sender,
            System.EventArgs e)
        {
            int iSelIndex = lbChainSequence.SelectedIndex;
            if (rbEndOfSequence.Checked && iSelIndex > 0 &&
                iSelIndex < m_Tran.ChainInfo.Length + 1)
            {
                MTransition.MChainInfo chain = m_Tran.ChainInfo[iSelIndex -
                    1];
                if (chain.Duration != MTransition.MChainInfo.MAX_DURATION)
                {
                    chain.Duration = MTransition.MChainInfo.MAX_DURATION;
                    lbChainSequence.Items[iSelIndex] = GetListBoxEntryString(
                        chain);
                    lbChainSequence.SelectedIndex = iSelIndex;
                }
            }
        }

        private void nsDuration_BeginValueDrag(object sender, decimal Value)
        {
            this.InitialDragPlayState = MFramework.Instance.Clock.Enabled;
            MFramework.Instance.Clock.Enabled = false;
            MFramework.Instance.Clock.RunUpEnabled = false;
        }

        private void nsDuration_EndValueDrag(object sender, decimal Value)
        {
            MFramework.Instance.Clock.Enabled = InitialDragPlayState;
            MFramework.Instance.Clock.RunUpEnabled = true;
            MFramework.Instance.Clock.RunUpTime(MFramework.Instance.Animation.CurrentTime);
        }
	}
}
