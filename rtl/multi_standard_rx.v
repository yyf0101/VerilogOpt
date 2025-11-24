
module multi_standard_rx(
    input  wire clk,
    input  wire rst,
    input  wire [1:0] mode_sel,
    input  wire signed [15:0] din_re,
    input  wire signed [15:0] din_im,
    input  wire din_valid,
    output wire [7:0] bits_out,
    output wire bits_valid
);
wire [11:0] fft_len;
wire [7:0]  cp_len;
wire [3:0]  mod_type;

mode_ctrl u_mode_ctrl(.clk(clk), .rst(rst), .mode_sel(mode_sel),
                      .fft_len(fft_len), .cp_len(cp_len), .mod_type(mod_type));

wire sync_found;
wire [15:0] freq_offset;

sync_detect u_sync(.clk(clk), .rst(rst), .din_re(din_re), .din_im(din_im),
                   .din_valid(din_valid), .fft_len(fft_len),
                   .sync_found(sync_found), .freq_offset(freq_offset));

demapper u_demapper(.clk(clk), .rst(rst), .sym_re(din_re), .sym_im(din_im),
                    .sym_valid(sync_found), .mod_type(mod_type),
                    .bits_out(bits_out), .bits_valid(bits_valid));
endmodule
