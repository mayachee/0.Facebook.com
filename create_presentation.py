#!/usr/bin/env python3
"""
IRC Project Process Presentation Generator
Creates a professional PowerPoint presentation for employer meetings
"""

from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.enum.text import PP_ALIGN
from pptx.dml.color import RGBColor

def create_presentation():
    # Create presentation object
    prs = Presentation()
    prs.slide_width = Inches(10)
    prs.slide_height = Inches(7.5)
    
    # Define color scheme
    TITLE_COLOR = RGBColor(31, 78, 121)  # Dark Blue
    ACCENT_COLOR = RGBColor(68, 114, 196)  # Blue
    TEXT_COLOR = RGBColor(64, 64, 64)  # Dark Gray
    
    def add_title_slide(title, subtitle):
        slide = prs.slides.add_slide(prs.slide_layouts[6])  # Blank layout
        
        # Add title
        title_box = slide.shapes.add_textbox(Inches(1), Inches(2.5), Inches(8), Inches(1))
        title_frame = title_box.text_frame
        title_frame.text = title
        title_para = title_frame.paragraphs[0]
        title_para.font.size = Pt(44)
        title_para.font.bold = True
        title_para.font.color.rgb = TITLE_COLOR
        title_para.alignment = PP_ALIGN.CENTER
        
        # Add subtitle
        subtitle_box = slide.shapes.add_textbox(Inches(1), Inches(3.8), Inches(8), Inches(0.8))
        subtitle_frame = subtitle_box.text_frame
        subtitle_frame.text = subtitle
        subtitle_para = subtitle_frame.paragraphs[0]
        subtitle_para.font.size = Pt(24)
        subtitle_para.font.color.rgb = ACCENT_COLOR
        subtitle_para.alignment = PP_ALIGN.CENTER
        
        return slide
    
    def add_content_slide(title, content_items):
        slide = prs.slides.add_slide(prs.slide_layouts[6])
        
        # Add title
        title_box = slide.shapes.add_textbox(Inches(0.5), Inches(0.5), Inches(9), Inches(0.8))
        title_frame = title_box.text_frame
        title_frame.text = title
        title_para = title_frame.paragraphs[0]
        title_para.font.size = Pt(32)
        title_para.font.bold = True
        title_para.font.color.rgb = TITLE_COLOR
        
        # Add content
        content_box = slide.shapes.add_textbox(Inches(0.8), Inches(1.5), Inches(8.4), Inches(5.5))
        text_frame = content_box.text_frame
        text_frame.word_wrap = True
        
        for i, item in enumerate(content_items):
            if i > 0:
                text_frame.add_paragraph()
            p = text_frame.paragraphs[i]
            p.text = item
            p.font.size = Pt(16)
            p.font.color.rgb = TEXT_COLOR
            p.space_after = Pt(12)
            if item.startswith('•') or item.startswith('✓') or item.startswith('📅') or item.startswith('📊'):
                p.level = 0
            elif item.startswith('  -'):
                p.level = 1
        
        return slide
    
    # Slide 1: Title
    add_title_slide(
        "IRC Server Development Process",
        "Efficient Workflow & Communication Strategy"
    )
    
    # Slide 2: Project Overview
    add_content_slide(
        "Project Overview",
        [
            "Current Status:",
            "• IRC Server Implementation in C++",
            "• Core components: Server architecture, Channel management, Command processing",
            "",
            "Key Deliverables:",
            "✓ Functional IRC server with multi-channel support",
            "✓ Complete command implementation",
            "✓ Comprehensive testing suite",
            "✓ Full documentation"
        ]
    )
    
    # Slide 3: Development Workflow
    add_content_slide(
        "Development Workflow - 4 Phase Approach",
        [
            "Phase 1: Planning & Analysis (Week 1)",
            "  - Requirements gathering and architecture design",
            "",
            "Phase 2: Core Development (Weeks 2-4)",
            "  - Server foundation and channel management",
            "",
            "Phase 3: Testing & QA (Week 5)",
            "  - Comprehensive testing and optimization",
            "",
            "Phase 4: Delivery & Documentation (Week 6)",
            "  - Final testing and handover"
        ]
    )
    
    # Slide 4: Communication Strategy
    add_content_slide(
        "Communication Strategy",
        [
            "📅 Daily Standups (5-10 minutes)",
            "  - Yesterday's progress, today's focus, blockers",
            "",
            "📊 Weekly Progress Reports",
            "  - Completed tasks, upcoming milestones, metrics",
            "",
            "📝 Bi-weekly Demos",
            "  - Live feature demonstrations",
            "  - Feedback collection and adjustment planning"
        ]
    )
    
    # Slide 5: Task Management
    add_content_slide(
        "Task Management System",
        [
            "Organized Workflow:",
            "BACKLOG → TO DO → IN PROGRESS → REVIEW → DONE",
            "",
            "Priority Levels:",
            "🔴 Critical: Core server functionality",
            "🟡 High: Channel & command features",
            "🟢 Medium: Additional commands",
            "🔵 Low: Nice-to-have features",
            "",
            "Tools: Git, Issue tracking, Documentation wiki"
        ]
    )
    
    # Slide 6: Quality Assurance
    add_content_slide(
        "Quality Assurance Process",
        [
            "Code Quality Standards:",
            "✓ Code reviews before merging",
            "✓ Consistent coding style and comprehensive comments",
            "✓ Memory leak prevention and error handling",
            "",
            "Testing Strategy:",
            "• Unit Tests: Individual component testing",
            "• Integration Tests: System-wide testing",
            "• Performance Tests: Load and stress testing",
            "",
            "Success Metrics: >80% code coverage, zero critical bugs"
        ]
    )
    
    # Slide 7: Risk Management
    add_content_slide(
        "Risk Management",
        [
            "Potential Risks & Mitigation:",
            "",
            "• Scope creep → Clear requirements, change control",
            "• Technical complexity → Research phase, proof of concepts",
            "• Timeline delays → Buffer time, regular check-ins",
            "• Integration issues → Continuous integration testing",
            "",
            "Contingency Plans:",
            "  - Alternative implementation approaches",
            "  - Flexible timeline adjustments"
        ]
    )
    
    # Slide 8: Deliverables
    add_content_slide(
        "Deliverables & Documentation",
        [
            "📦 Code Deliverables:",
            "  - Complete source code with Makefile",
            "  - Configuration files and test suite",
            "",
            "📚 Documentation:",
            "  - Technical architecture document",
            "  - API/Command reference guide",
            "  - Setup & installation guide",
            "  - User manual and maintenance guide",
            "",
            "🔍 Quality Reports:",
            "  - Test coverage and performance benchmarks"
        ]
    )
    
    # Slide 9: Timeline
    add_content_slide(
        "6-Week Development Timeline",
        [
            "Week 1: Requirements & Design",
            "  - Architecture finalized, environment setup",
            "",
            "Weeks 2-3: Core Implementation",
            "  - Server socket handling, client connections",
            "",
            "Week 4: Advanced Features",
            "  - Channel operations, MODE command",
            "",
            "Week 5: Testing & Refinement",
            "  - Comprehensive testing, bug fixes",
            "",
            "Week 6: Finalization",
            "  - Documentation completion, deployment prep"
        ]
    )
    
    # Slide 10: Communication Channels
    add_content_slide(
        "Communication Channels",
        [
            "💬 Daily Communication:",
            "  - Slack/Email for quick updates",
            "  - Immediate blocker notifications",
            "",
            "📞 Scheduled Meetings:",
            "  - Monday: Week planning (30 min)",
            "  - Wednesday: Mid-week check-in (15 min)",
            "  - Friday: Week review & demo (45 min)",
            "",
            "🚨 Emergency Protocol:",
            "  - Critical issues: Immediate notification",
            "  - Response time: < 2 hours"
        ]
    )
    
    # Slide 11: Success Criteria
    add_content_slide(
        "Success Criteria",
        [
            "✅ Functional Requirements:",
            "  - All specified commands implemented",
            "  - Multi-client support and channel management",
            "",
            "✅ Quality Requirements:",
            "  - No memory leaks, passes all test cases",
            "  - Code reviewed and documentation complete",
            "",
            "✅ Performance Requirements:",
            "  - Handles 100+ concurrent clients",
            "  - Response time < 100ms",
            "  - Stable under load"
        ]
    )
    
    # Slide 12: Benefits
    add_content_slide(
        "Benefits of This Process",
        [
            "🎯 Transparency:",
            "  - Clear visibility into progress, no surprises",
            "",
            "⚡ Efficiency:",
            "  - Structured workflow, early issue detection",
            "",
            "🏆 Quality:",
            "  - Systematic testing, code review process",
            "",
            "🤝 Collaboration:",
            "  - Regular communication, feedback integration",
            "  - Aligned expectations"
        ]
    )
    
    # Slide 13: Your Role
    add_content_slide(
        "Your Role & Expectations",
        [
            "What I Need From You:",
            "",
            "📋 Requirements Clarification:",
            "  - Timely responses to questions",
            "  - Clear specification of needs",
            "",
            "🔄 Feedback:",
            "  - Review demo sessions",
            "  - Provide input on features",
            "",
            "⏰ Availability:",
            "  - Weekly meeting attendance",
            "  - Response to critical issues"
        ]
    )
    
    # Slide 14: Next Steps
    add_content_slide(
        "Next Steps",
        [
            "Immediate Actions:",
            "",
            "1. This Week:",
            "  - Finalize requirements and confirm timeline",
            "  - Set up communication channels",
            "",
            "2. Next Week:",
            "  - Begin core development",
            "  - First progress update and demo preparation",
            "",
            "3. Ongoing:",
            "  - Regular updates and continuous feedback",
            "  - Iterative improvements"
        ]
    )
    
    # Slide 15: Questions
    add_content_slide(
        "Questions & Discussion",
        [
            "Let's Discuss:",
            "",
            "• Timeline adjustments needed?",
            "• Communication preferences?",
            "• Specific concerns or priorities?",
            "• Additional requirements?",
            "",
            "",
            "Contact Information:",
            "📧 Email: [your.email@example.com]",
            "💬 Slack: @yourname"
        ]
    )
    
    # Slide 16: Thank You
    add_title_slide(
        "Thank You!",
        "Ready to Build Something Great Together"
    )
    
    # Save presentation
    prs.save('/vercel/sandbox/IRC_Project_Process.pptx')
    print("✓ PowerPoint presentation created successfully!")
    print("  File: IRC_Project_Process.pptx")
    print("  Total slides: 16")

if __name__ == "__main__":
    create_presentation()
