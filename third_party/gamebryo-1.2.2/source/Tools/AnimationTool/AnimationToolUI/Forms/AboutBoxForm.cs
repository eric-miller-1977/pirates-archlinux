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
using NiManagedToolInterface;
using System.Reflection;

namespace AnimationToolUI
{
	/// <summary>
	/// Summary description for HelpForm.
	/// </summary>
	public class AboutBoxForm : System.Windows.Forms.Form
	{
        private System.Windows.Forms.Button btnOK;
        private System.Windows.Forms.PictureBox pictNDLLogo;
        private System.Windows.Forms.Label lblAboutText;
        private System.Windows.Forms.LinkLabel lnklblNDLWebsite;

        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.Container components = null;

		public AboutBoxForm()
		{
			//
			// Required for Windows Form Designer support
			//
			InitializeComponent();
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
            System.Resources.ResourceManager resources = new System.Resources.ResourceManager(typeof(AboutBoxForm));
            this.btnOK = new System.Windows.Forms.Button();
            this.pictNDLLogo = new System.Windows.Forms.PictureBox();
            this.lblAboutText = new System.Windows.Forms.Label();
            this.lnklblNDLWebsite = new System.Windows.Forms.LinkLabel();
            this.SuspendLayout();
            // 
            // btnOK
            // 
            this.btnOK.Anchor = System.Windows.Forms.AnchorStyles.Bottom;
            this.btnOK.FlatStyle = System.Windows.Forms.FlatStyle.System;
            this.btnOK.Location = new System.Drawing.Point(241, 200);
            this.btnOK.Name = "btnOK";
            this.btnOK.Size = new System.Drawing.Size(72, 32);
            this.btnOK.TabIndex = 0;
            this.btnOK.Text = "OK";
            this.btnOK.Click += new System.EventHandler(this.btnOK_Click);
            // 
            // pictNDLLogo
            // 
            this.pictNDLLogo.Image = ((System.Drawing.Image)(resources.GetObject("pictNDLLogo.Image")));
            this.pictNDLLogo.Location = new System.Drawing.Point(16, 56);
            this.pictNDLLogo.Name = "pictNDLLogo";
            this.pictNDLLogo.Size = new System.Drawing.Size(128, 64);
            this.pictNDLLogo.SizeMode = System.Windows.Forms.PictureBoxSizeMode.AutoSize;
            this.pictNDLLogo.TabIndex = 1;
            this.pictNDLLogo.TabStop = false;
            // 
            // lblAboutText
            // 
            this.lblAboutText.Anchor = ((System.Windows.Forms.AnchorStyles)(((System.Windows.Forms.AnchorStyles.Top | System.Windows.Forms.AnchorStyles.Left) 
                | System.Windows.Forms.AnchorStyles.Right)));
            this.lblAboutText.Location = new System.Drawing.Point(160, 16);
            this.lblAboutText.Name = "lblAboutText";
            this.lblAboutText.Size = new System.Drawing.Size(384, 152);
            this.lblAboutText.TabIndex = 1;
            this.lblAboutText.Text = @"Gamebryo Animation Tool Version %ANIMTOOLVERSION%
For use with Gamebryo %GAMEBRYOVERSION%
Built on %RENDERERVERSION%

Copyright © 1996-2005 Numerical Design Limited
All Rights Reserved

This software is supplied under the terms of a license agreement or nondisclosure agreement with Numerical Design Limited and may not be copied or disclosed except in accordance with the terms of that agreement.

Numerical Design Limited, Chapel Hill, North Carolina 27514
";
            // 
            // lnklblNDLWebsite
            // 
            this.lnklblNDLWebsite.AutoSize = true;
            this.lnklblNDLWebsite.Location = new System.Drawing.Point(160, 176);
            this.lnklblNDLWebsite.Name = "lnklblNDLWebsite";
            this.lnklblNDLWebsite.TabIndex = 2;
            this.lnklblNDLWebsite.TabStop = true;
            this.lnklblNDLWebsite.Text = "http://www.ndl.com";
            this.lnklblNDLWebsite.LinkClicked += new System.Windows.Forms.LinkLabelLinkClickedEventHandler(this.lnklblNDLWebsite_LinkClicked);
            // 
            // AboutBoxForm
            // 
            this.AcceptButton = this.btnOK;
            this.AutoScaleBaseSize = new System.Drawing.Size(5, 13);
            this.ClientSize = new System.Drawing.Size(554, 248);
            this.ControlBox = false;
            this.Controls.Add(this.lnklblNDLWebsite);
            this.Controls.Add(this.lblAboutText);
            this.Controls.Add(this.pictNDLLogo);
            this.Controls.Add(this.btnOK);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.Name = "AboutBoxForm";
            this.ShowInTaskbar = false;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "About Gamebryo Animation Tool";
            this.Load += new System.EventHandler(this.AboutBoxForm_Load);
            this.ResumeLayout(false);

        }
		#endregion

        private void btnOK_Click(object sender, System.EventArgs e)
        {
            this.Close();
        }

        private void lnklblNDLWebsite_LinkClicked(object sender,
            System.Windows.Forms.LinkLabelLinkClickedEventArgs e)
        {
            System.Diagnostics.Process.Start(lnklblNDLWebsite.Text);
        }

        private void AboutBoxForm_Load(object sender, System.EventArgs e)
        {
            string strGamebryoVersion = MUtility.GetGamebryoVersion();
            string strAppVersion = Application.ProductVersion;
            string strRendererVersion = MRenderer.GetRendererName();
            string strText = lblAboutText.Text;
            strText = strText.Replace("%GAMEBRYOVERSION%", strGamebryoVersion);
            strText = strText.Replace("%ANIMTOOLVERSION%", strAppVersion);
            strText = strText.Replace("%RENDERERVERSION%", strRendererVersion);
            lblAboutText.Text = strText;
        }
	}
}
