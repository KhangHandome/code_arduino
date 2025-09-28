using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace CodePC
{
    public partial class Form1 : Form
    {
        string data_rev; 
        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Load(object sender, EventArgs e)
        {
            string[] port_name = SerialPort.GetPortNames();
            comboBox1.DataSource = port_name;
        }

        private void button1_Click(object sender, EventArgs e)
        {
            string port_select = comboBox1.SelectedItem.ToString();
            
            if (serialPort1.IsOpen)
            {
                // DO no thing
            }
            else
            {
                serialPort1.PortName = port_select;
                serialPort1.Open();
            }
            timer1.Enabled = true;
        }

        private void button2_Click(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                serialPort1.Close();
            }
            timer1.Enabled = false;
        }

        private void serialPort1_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            data_rev = serialPort1.ReadLine();
        }

        private void timer1_Tick(object sender, EventArgs e)
        {
            nhiet_do_nhan.Text = "Nhiệt độ hiện tại :" + data_rev;
        }

        private void button3_Click(object sender, EventArgs e)
        {
            if (serialPort1.IsOpen)
            {
                serialPort1.WriteLine(nhiet_do_gui.Text);
            }
        }
    }
}
